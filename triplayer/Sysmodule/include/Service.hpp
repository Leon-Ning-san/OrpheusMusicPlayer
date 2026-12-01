#ifndef MAINSERVICE_HPP
#define MAINSERVICE_HPP

#include <atomic>
#include <cstdint>
#include <ctime>
#include <deque>
#include <shared_mutex>
#include <string>
#include <vector>
#include "ipc/Command.hpp"
#include "ipc/Result.hpp"
#include "ipc/Server.hpp"
#include "Types.hpp"

class Audio;
class Config;
class Database;
class PlayQueue;
namespace Source {
    class Source;
};

class MainService {
    private:
        enum class SongAction {
            Previous,
            Next,
            Replay,
            Nothing
        };

        Audio * audio;
        Config * cfg;
        Database * db;
        Ipc::Server * ipcServer;
        PlayQueue * queue;
        std::deque<SongID> subQueue;

        // Direct path-based queue (allows Orpheus.nro and Overlay to work without data.sqlite3)
        std::vector<std::string> pathQueue;
        int32_t pathQueueIdx;
        bool usePathMode;
        bool pathShuffled;
        double pendingStartSec;
        std::string curPath;
        std::string curTitle;
        std::string curArtist;
        uint32_t rngState;

        std::atomic<bool> exit_;
        std::atomic<double> muteLevel;
        std::string playingFrom;
        std::atomic<std::time_t> pressTime;
        std::atomic<RepeatMode> repeatMode;
        std::atomic<SongAction> songAction;
        std::atomic<double> seekTo;
        std::atomic<double> seekSecTarget;
        std::atomic<bool> watchGpio;
        std::atomic<bool> watchHid;
        std::atomic<bool> watchSleep;

        std::shared_mutex qMutex;
        std::shared_mutex sMutex;
        std::shared_mutex sqMutex;
        Source::Source * source;

        std::shared_mutex cMutex;
        std::atomic<bool> combosUpdated;
        std::string comboNextString;
        std::string comboPlayString;
        std::string comboPrevString;

        std::mutex dbMutex;
        std::atomic<bool> dbLocked;

        void updateConfig();
        Ipc::Result commandThread(Ipc::Request *);
        uint32_t scanMusicRootsLocked();
        void scanDirRecursiveLocked(const char * dirPath, int depth);
        void extractTitleFromPath(const std::string & path, std::string & outTitle, std::string & outArtist);
        uint32_t nextRand();

    public:
        MainService();

        void exit();

        void gpioEventThread();
        void hidEventThread();
        void ipcThread();
        void playbackThread();
        void sleepEventThread();

        ~MainService();
};

#endif
