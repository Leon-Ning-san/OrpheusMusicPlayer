#include "nx/Audio.hpp"
#include "nx/NX.hpp"
#include "Service.hpp"
#include <switch.h>

// Reduced to 512 KiB (0x80000): audio buffers are static, decoders are pure C,
// and SQLite opens only if TriPlayer's database exists. Keeps total RAM < 1 MiB for HOS 19/20/21+.
#define INNER_HEAP_SIZE (size_t)(512 * 1024)

extern "C" {
    u32 __nx_applet_type = AppletType_None;
    u32 __nx_fs_num_sessions = 1;

    size_t nx_inner_heap_size = INNER_HEAP_SIZE;
    char   nx_inner_heap[INNER_HEAP_SIZE];

    void __libnx_initheap(void);
    void __appInit(void);
    void __appExit(void);
}

void __libnx_initheap(void) {
    void*  addr = nx_inner_heap;
    size_t size = nx_inner_heap_size;

    extern char* fake_heap_start;
    extern char* fake_heap_end;

    fake_heap_start = (char*)addr;
    fake_heap_end   = (char*)addr + size;
}

void __appInit(void) {
    NX::startServices();
}

void __appExit(void) {
    NX::stopServices();
}

void audioThread(void * arg) {
    static_cast<Audio *>(arg)->process();
}

void serviceGpioThread(void * arg) {
    static_cast<MainService *>(arg)->gpioEventThread();
}

void serviceIpcThread(void * arg) {
    static_cast<MainService *>(arg)->ipcThread();
}

void servicePowerThread(void * arg) {
    static_cast<MainService *>(arg)->sleepEventThread();
}

int main(int argc, char * argv[]) {
    (void)argc;
    (void)argv;

    MainService * service = new MainService();

    NX::Thread::create("audio", audioThread, Audio::getInstance());
    NX::Thread::create("gpio", serviceGpioThread, service);
    NX::Thread::create("ipc", serviceIpcThread, service);
    NX::Thread::create("power", servicePowerThread, service);

    service->playbackThread();

    Audio::getInstance()->exit();
    NX::Thread::join("power");
    NX::Thread::join("ipc");
    NX::Thread::join("gpio");
    NX::Thread::join("audio");

    delete service;
    return 0;
}
