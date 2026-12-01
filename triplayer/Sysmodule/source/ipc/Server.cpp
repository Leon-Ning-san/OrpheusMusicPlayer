#include "ipc/Server.hpp"
#include "Log.hpp"

namespace Ipc {
    constexpr uint64_t waitTimeout = 50000000ULL; /* 50 ms so Quit exits without hanging */

    Server::Server(const std::string & name, const size_t maxClients) {
        this->error_ = false;
        this->handler = nullptr;
        this->maxHandles = maxClients + 1;
        this->handles.reserve(this->maxHandles);

        if (maxClients < 1 || maxClients > MAX_WAIT_OBJECTS - 1) {
            Log::writeError("[IPC] Invalid number of sessions requested");
            this->error_ = true;
            return;
        }

        Handle serverHandle = INVALID_HANDLE;
        this->serverName = smEncodeName(name.c_str());
        ::Result rc = smRegisterService(&serverHandle, this->serverName, false, maxClients);
        if (R_FAILED(rc)) {
            Log::writeError("[IPC] Couldn't create server: " + std::to_string(rc));
            this->error_ = true;
            return;
        }

        Log::writeSuccess("[IPC] Server started");
        this->handles.push_back(serverHandle);
    }

    bool Server::processSession(const int32_t index) {
        if (index <= 0 || static_cast<size_t>(index) >= this->handles.size()) {
            return true;
        }

        int tmp = 0;
        ::Result rc = svcReplyAndReceive(&tmp, &this->handles[index], 1, 0, waitTimeout);
        if (rc == KERNELRESULT(TimedOut)) {
            return true;
        }
        if (R_FAILED(rc)) {
            svcCloseHandle(this->handles[index]);
            this->handles.erase(this->handles.begin() + index);
            return true;
        }

        Request * request = Request::fromTLS();
        if (!request) {
            svcCloseHandle(this->handles[index]);
            this->handles.erase(this->handles.begin() + index);
            return true;
        }

        bool closeSession = false;
        switch (request->type()) {
            case Request::Type::Request: {
                uint32_t result = this->handler ? this->handler(request) : 0;
                request->setResult(result);
                request->toResponseTLS();
                break;
            }

            case Request::Type::Close:
                request->setResult(0);
                request->toResponseTLS();
                closeSession = true;
                break;

            default:
                request->setResult(MAKERESULT(11, 403));
                request->toResponseTLS();
                break;
        }

        rc = svcReplyAndReceive(&tmp, &this->handles[index], 0, this->handles[index], 0);
        if (rc == KERNELRESULT(TimedOut)) {
            rc = 0;
        }
        delete request;

        if (R_FAILED(rc) || closeSession) {
            svcCloseHandle(this->handles[index]);
            this->handles.erase(this->handles.begin() + index);
        }

        return true;
    }

    bool Server::processNewSession() {
        Handle session = INVALID_HANDLE;
        ::Result rc = svcAcceptSession(&session, this->handles[0]);
        if (R_SUCCEEDED(rc)) {
            if (this->handles.size() >= this->maxHandles) {
                svcCloseHandle(session);
            } else {
                this->handles.push_back(session);
            }
            return true;
        }
        return true;
    }

    void Server::setRequestHandler(Handler f) {
        this->handler = f;
    }

    bool Server::process(const std::atomic<bool> * stopFlag) {
        if (this->error_ || this->handles.empty()) {
            return false;
        }
        if (stopFlag && stopFlag->load()) {
            return false;
        }

        int32_t handleIndex = -1;
        ::Result rc = svcWaitSynchronization(&handleIndex, &this->handles[0], this->handles.size(), waitTimeout);
        if (rc == KERNELRESULT(TimedOut)) {
            return (!stopFlag || !stopFlag->load()) && !this->error_;
        }

        if (R_SUCCEEDED(rc)) {
            if (handleIndex < 0 || static_cast<uint32_t>(handleIndex) >= this->handles.size()) {
                return !this->error_;
            }

            if (handleIndex != 0) {
                this->processSession(handleIndex);
            } else {
                this->processNewSession();
            }
        } else if (handleIndex > 0 && static_cast<size_t>(handleIndex) < this->handles.size()) {
            svcCloseHandle(this->handles[handleIndex]);
            this->handles.erase(this->handles.begin() + handleIndex);
        }

        return (!stopFlag || !stopFlag->load()) && !this->error_;
    }

    Server::~Server() {
        for (size_t i = 1; i < this->handles.size(); i++) {
            svcCloseHandle(this->handles[i]);
        }
        if (!this->handles.empty()) {
            svcCloseHandle(this->handles[0]);
            smUnregisterService(this->serverName);
        }
    }
}
