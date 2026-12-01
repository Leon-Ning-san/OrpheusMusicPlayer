#ifndef NX_AUDIO_HPP
#define NX_AUDIO_HPP

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include "Types.hpp"

// Fixed TriPlayer Audio backend:
// Replaces permanently-held audren (Issue #70/#31/#39/#80) with on-demand libnx audout
// (4 x 4096 page-aligned stereo 48kHz buffers) released cleanly on Pause / Stop / Sleep.
class Audio {
    public:
        enum class Status {
            Playing,
            Paused,
            Stopped
        };

    private:
        Audio();

        static Audio * instance;
        std::mutex mutex;
        std::atomic<bool> exit_;
        std::atomic<bool> success;
        std::atomic<bool> audOutOpen;

        std::atomic<Status> status_;
        std::atomic<Status> action;
        std::atomic<double> vol;

        long srcRate;
        int channels;
        double rsPos;
        int16_t rsLast[2];
        bool rsHasLast;

        std::atomic<int> sampleOffset;
        std::atomic<uint64_t> playedOutFrames48k;
        std::atomic<bool> sourceEof;

        void closeAudoutLocked();

    public:
        Audio(Audio const &) = delete;
        void operator=(Audio const &) = delete;

        static Audio * getInstance();

        bool initialized();
        void exit();

        void addBuffer(uint8_t * buf, size_t sz);
        bool bufferAvailable();
        size_t bufferSize();
        void markSourceDone();

        bool newSong(long rate, int ch, Format fmt);

        void resume();
        void pause();
        void stop();
        bool waitUntilAudoutReleased(int timeoutMs);
        Status status();

        int samplesPlayed();
        void setSamplesPlayed(int samples);

        double volume();
        void setVolume(double v);

        void process();

        ~Audio();
};

#endif
