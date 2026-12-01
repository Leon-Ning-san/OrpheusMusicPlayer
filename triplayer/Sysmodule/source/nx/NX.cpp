#include "Log.hpp"
#include "nx/File.hpp"
#include "nx/NX.hpp"
#include <mutex>
#include <switch.h>
#include <thread>
#include <unordered_map>

namespace NX {
    void logError(const std::string & service, const Result & rc) {
        Log::writeError("[NX] Failed to initialize " + service + ": " + std::to_string(rc));
    }

    static bool fsInitialized   = false;
    static bool gpioInitialized = false;
    static bool pscmInitialized = false;
    static bool smInitialized   = false;

    // Fix #70/#80: Do NOT initialize audren globally on boot.
    // Audio::process opens libnx audout only while actively playing and releases it on pause/stop/sleep.
    bool startServices() {
        if (fsInitialized || gpioInitialized || pscmInitialized || smInitialized) {
            return true;
        }

        Result rc = smInitialize();
        if (R_SUCCEEDED(rc)) {
            smInitialized = true;
        } else {
            return false;
        }

        rc = fsInitialize();
        if (R_SUCCEEDED(rc)) {
            fsdevMountSdmc();
            fsInitialized = File::initializeService();
        }
        if (!fsInitialized) {
            return false;
        }

        Log::openFile("/switch/TriPlayer/sysmodule.log", Log::Level::Warning);

        rc = setsysInitialize();
        if (R_SUCCEEDED(rc)) {
            SetSysFirmwareVersion fw;
            if (R_SUCCEEDED(setsysGetFirmwareVersion(&fw))) {
                hosversionSet(MAKEHOSVERSION(fw.major, fw.minor, fw.micro));
            }
            setsysExit();
        }

        rc = gpioInitialize();
        if (R_SUCCEEDED(rc)) {
            gpioInitialized = true;
        } else {
            logError("gpio", rc);
        }

        // Fix #77: Never call hidInitialize() / padConfigureInput() inside sysmodule
        // to avoid interfering with game/HOS Npad and R-button state.

        rc = pscmInitialize();
        if (R_SUCCEEDED(rc)) {
            pscmInitialized = true;
        } else {
            logError("pscm", rc);
        }

        return true;
    }

    void stopServices() {
        if (pscmInitialized) {
            pscmExit();
            pscmInitialized = false;
        }

        if (gpioInitialized) {
            gpioExit();
            gpioInitialized = false;
        }

        Log::closeFile();

        if (fsInitialized) {
            File::closeService();
            fsdevUnmountAll();
            fsExit();
            fsInitialized = false;
        }

        if (smInitialized) {
            smExit();
            smInitialized = false;
        }
    }

    namespace Fs {
        void setHighPriority(const bool b) {
            if (hosversionAtLeast(5, 0, 0)) {
                fsSetPriority(b ? FsPriority_Realtime : FsPriority_Normal);
            }
        }
    };

    namespace Gpio {
        static bool gpioPrepared = false;
        static GpioPadSession gpioSession;
        static GpioValue gpioLastValue = GpioValue_High;

        bool prepare() {
            if (!gpioInitialized) {
                return false;
            }
            if (gpioPrepared) {
                return true;
            }
            gpioLastValue = GpioValue_High;
            Result rc = gpioOpenSession(&gpioSession, (GpioPadName)0x15);
            if (R_SUCCEEDED(rc)) {
                gpioPadGetValue(&gpioSession, &gpioLastValue);
                gpioPrepared = true;
                return true;
            }
            return false;
        }

        void cleanup() {
            if (gpioPrepared) {
                gpioPadClose(&gpioSession);
                gpioPrepared = false;
            }
        }

        bool headsetUnplugged() {
            if (!gpioPrepared) {
                return false;
            }
            GpioValue currentValue = gpioLastValue;
            Result rc = gpioPadGetValue(&gpioSession, &currentValue);
            if (R_FAILED(rc)) {
                return false;
            }
            bool unplugged = (gpioLastValue == GpioValue_Low && currentValue == GpioValue_High);
            gpioLastValue = currentValue;
            return unplugged;
        }
    };

    namespace Hid {
        bool prepare() {
            // Disabled by default to prevent #77 R-key interference on HOS 12+;
            // in-game control is handled cleanly via Tesla Overlay.
            return false;
        }

        void cleanup() {}

        bool comboPressed(const std::vector<Button> &) {
            return false;
        }
    };

    namespace Psc {
        constexpr u32 pscDependencies[] = {PscPmModuleId_Audio};
        constexpr PscPmModuleId pscModuleId = (PscPmModuleId)690;
        static PscPmModule pscModule;
        static bool pscPrepared = false;
        static std::function<void()> pscSleepFunc = nullptr;
        static std::function<void()> pscWakeFunc = nullptr;

        bool prepare() {
            if (!pscmInitialized) {
                return false;
            }
            if (pscPrepared) {
                return true;
            }
            Result rc = pscmGetPmModule(&pscModule, pscModuleId, pscDependencies, sizeof(pscDependencies) / sizeof(u32), true);
            if (R_SUCCEEDED(rc)) {
                pscPrepared = true;
                return true;
            }
            return false;
        }

        void cleanup() {
            if (pscPrepared) {
                pscPmModuleFinalize(&pscModule);
                pscPmModuleClose(&pscModule);
                pscPrepared = false;
            }
        }

        void monitor(const size_t ms) {
            u64 ns = static_cast<u64>(ms) * 1000000ULL;
            if (!pscPrepared) {
                svcSleepThread(ns);
                return;
            }

            Result rc = eventWait(&pscModule.event, ns);
            if (R_VALUE(rc) == KERNELRESULT(TimedOut)) {
                return;
            } else if (R_VALUE(rc) == KERNELRESULT(Cancelled)) {
                svcSleepThread(ns);
                return;
            }

            PscPmState eventState;
            u32 flags;
            rc = pscPmModuleGetRequest(&pscModule, &eventState, &flags);
            if (R_FAILED(rc)) {
                return;
            }

            switch (eventState) {
                case PscPmState_ReadySleep:
                case PscPmState_ReadySleepCritical:
                case PscPmState_ReadyShutdown:
                    if (pscSleepFunc != nullptr) {
                        pscSleepFunc();
                    }
                    break;
                case PscPmState_ReadyAwaken:
                    if (pscWakeFunc != nullptr) {
                        pscWakeFunc();
                    }
                    break;
                default:
                    break;
            }

            pscPmModuleAcknowledge(&pscModule, eventState);
        }

        void setSleepFunc(const std::function<void()> & f) {
            pscSleepFunc = f;
        }

        void setWakeFunc(const std::function<void()> & f) {
            pscWakeFunc = f;
        }
    };

    namespace Thread {
        static std::unordered_map<std::string, std::thread> threads;
        static std::mutex threadMutex;

        bool create(const std::string & id, void(*func)(void *), void * arg, const size_t) {
            std::scoped_lock<std::mutex> mtx(threadMutex);
            if (threads.count(id) > 0) {
                return false;
            }
            threads.emplace(id, std::thread(func, arg));
            return true;
        }

        void join(const std::string & id) {
            std::thread th;
            {
                std::scoped_lock<std::mutex> mtx(threadMutex);
                auto it = threads.find(id);
                if (it == threads.end()) {
                    return;
                }
                th = std::move(it->second);
                threads.erase(it);
            }
            if (th.joinable()) {
                th.join();
            }
        }

        void sleepNano(const size_t ns) {
            svcSleepThread(ns);
        }

        void sleepMilli(const size_t ms) {
            sleepNano(ms * 1000000ULL);
        }
    }
};
