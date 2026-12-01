#ifndef IPC_SERVER_HPP
#define IPC_SERVER_HPP

#include <atomic>
#include <functional>
#include "ipc/Request.hpp"

namespace Ipc {
    typedef std::function<uint32_t(Request *)> Handler;

    class Server {
        private:
            SmServiceName serverName;
            bool error_;
            Handler handler;

            std::vector<Handle> handles;
            size_t maxHandles;

            bool processSession(const int32_t);
            bool processNewSession();

        public:
            Server(const std::string &, const size_t);

            void setRequestHandler(Handler);

            // Processes events with a 50ms timeout so stopFlag terminates cleanly on Quit
            bool process(const std::atomic<bool> * stopFlag = nullptr);

            ~Server();
    };
};

#endif
