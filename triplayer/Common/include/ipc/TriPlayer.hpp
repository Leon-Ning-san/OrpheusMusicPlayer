#ifndef IPC_TRIPLAYER_HPP
#define IPC_TRIPLAYER_HPP

#include <cstdint>
#include <string>
#include <vector>

namespace TriPlayer {
    constexpr uint32_t PATH_META_MAGIC = 0x47425254u; /* 'TRBG' */

    enum class Repeat {
        Off,
        One,
        All
    };

    enum class Shuffle {
        Off,
        On
    };

    enum class Status {
        Playing,
        Paused,
        Stopped,
        Error
    };

    struct PathMeta {
        uint32_t magic;
        uint32_t status;
        uint32_t repeat;
        uint32_t shuffle;
        int32_t  queue_index;
        uint32_t queue_count;
        float    volume;
        double   pos_sec;
        double   dur_sec;
        uint32_t sample_rate;
        uint32_t channels;
        char     path[512];
        char     title[192];
        char     artist[128];
    };

    bool initialize();
    void exit();

    bool getVersion(std::string & outVersion);

    bool resume();
    bool pause();
    bool previous();
    bool next();

    bool getVolume(double & outVolume);
    bool setVolume(const double volume);
    bool mute();
    bool unmute(double & outVolume);

    bool getSubQueue(std::vector<int> & outIDs);
    bool getSubQueueSize(size_t & outCount);
    bool addToSubQueue(const int ID);
    bool removeFromSubQueue(const size_t pos);
    bool skipSubQueueSongs(const size_t count);

    bool getQueue(std::vector<int> & outIDs);
    bool getQueueSize(size_t & outCount);
    bool setQueue(const std::vector<int> & IDs);
    bool getQueueIdx(size_t & outPos);
    bool setQueueIdx(const size_t pos);
    bool removeFromQueue(const size_t pos);

    bool getRepeatMode(Repeat & outMode);
    bool setRepeatMode(const Repeat mode);

    bool getShuffleMode(Shuffle & outMode);
    bool setShuffleMode(const Shuffle mode);

    bool getSongID(int & outID);
    bool getStatus(Status & outStatus);

    bool getPosition(double & outPos);
    bool setPosition(const double pos);

    bool getPlayingFromText(std::string & outText);
    bool setPlayingFromText(const std::string & text);

    bool requestDatabaseLock();
    bool releaseDatabaseLock();

    bool reloadConfig();
    bool reset();
    bool stopSysmodule();

    // Extended path-based helpers
    bool playPath(const std::string & path, const double startSec = 0.0);
    bool clearPathQueue();
    bool addPathToQueue(const std::string & path);
    bool playPathIndex(const int32_t index, const double startSec = 0.0);
    bool getPathMeta(PathMeta & outMeta);
    bool scanMusicDir(uint32_t & outCount);
    bool seekSeconds(const double sec);
};

#endif
