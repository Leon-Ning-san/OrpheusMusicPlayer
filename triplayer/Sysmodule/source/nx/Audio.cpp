#include "nx/Audio.hpp"
#include "nx/NX.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdalign.h>
#include <switch.h>

namespace {
    constexpr int OUT_RATE = 48000;
    constexpr int AUD_NUM_BUFS = 4;
    constexpr int AUD_BUF_FRAMES = 4096;
    constexpr int AUD_BUF_BYTES = AUD_BUF_FRAMES * 2 * static_cast<int>(sizeof(int16_t));
    constexpr uint64_t RING_FRAMES = 48000 * 4; /* ~4s 48kHz stereo staging FIFO */

    alignas(0x1000) int16_t g_audPcm[AUD_NUM_BUFS][AUD_BUF_FRAMES * 2];
    AudioOutBuffer g_audBuf[AUD_NUM_BUFS];
    uint32_t g_audBufFrames[AUD_NUM_BUFS];
    int g_inflight[AUD_NUM_BUFS];
    int g_inHead = 0, g_inTail = 0, g_inCnt = 0;
    int g_nextBuf = 0;
    bool g_audInited = false;
    bool g_audStarted = false;

    int16_t g_ring[RING_FRAMES * 2];
    uint64_t g_ringW = 0;
    uint64_t g_ringR = 0;

    inline int16_t downmixSample(const int16_t * frm, int ch, int lr) {
        if (ch <= 1) return frm[0];
        if (ch == 2) return frm[lr];
        int32_t v = frm[lr];
        if (ch >= 3) v += (frm[2] * 7) / 10;
        if (ch >= 6) v += (frm[4 + lr] * 7) / 10;
        if (ch >= 8) v += (frm[6 + lr] * 5) / 10;
        v = (v * 3) / 4;
        if (v > 32767) v = 32767;
        if (v < -32768) v = -32768;
        return static_cast<int16_t>(v);
    }

    inline uint64_t ringUsed() {
        return (g_ringW >= g_ringR) ? (g_ringW - g_ringR) : 0;
    }

    inline uint64_t ringFree() {
        uint64_t u = ringUsed();
        return (u < RING_FRAMES) ? (RING_FRAMES - u) : 0;
    }
}

Audio * Audio::instance = nullptr;

Audio * Audio::getInstance() {
    if (instance == nullptr) {
        instance = new Audio();
    }
    return instance;
}

Audio::Audio() {
    this->exit_ = false;
    this->success = true;
    this->audOutOpen = false;
    this->status_ = Status::Stopped;
    this->action = Status::Stopped;
    this->vol = 100.0;
    this->srcRate = OUT_RATE;
    this->channels = 2;
    this->rsPos = 0.0;
    this->rsLast[0] = this->rsLast[1] = 0;
    this->rsHasLast = false;
    this->sampleOffset = 0;
    this->playedOutFrames48k = 0;
    this->sourceEof = false;

    std::memset(g_audPcm, 0, sizeof(g_audPcm));
    std::memset(g_audBuf, 0, sizeof(g_audBuf));
    std::memset(g_audBufFrames, 0, sizeof(g_audBufFrames));
    g_ringW = g_ringR = 0;
    g_inHead = g_inTail = g_inCnt = g_nextBuf = 0;
}

bool Audio::initialized() {
    return this->success;
}

void Audio::exit() {
    this->exit_ = true;
}

void Audio::closeAudoutLocked() {
    if (g_audInited) {
        while (g_inCnt > 0) {
            AudioOutBuffer * rel = nullptr;
            u32 relCnt = 0;
            if (R_FAILED(audoutWaitPlayFinish(&rel, &relCnt, 0)) || relCnt == 0) break;
            for (u32 i = 0; i < relCnt && g_inCnt > 0; i++) {
                int bi = g_inflight[g_inHead];
                this->playedOutFrames48k += g_audBufFrames[bi];
                g_inHead = (g_inHead + 1) % AUD_NUM_BUFS;
                g_inCnt--;
            }
        }
        if (g_audStarted) {
            audoutStopAudioOut();
            g_audStarted = false;
        }
        audoutExit();
        g_audInited = false;
        NX::Fs::setHighPriority(false);
    }

    // Rewind any unplayed audout buffers back into staging ring when pausing
    if (this->status_ == Status::Paused && g_inCnt > 0) {
        uint64_t unplayed = 0;
        for (int i = 0; i < g_inCnt; i++) {
            int bi = g_inflight[(g_inHead + i) % AUD_NUM_BUFS];
            unplayed += g_audBufFrames[bi];
        }
        if (unplayed > 0 && g_ringR >= unplayed && (g_ringW - (g_ringR - unplayed)) <= RING_FRAMES) {
            g_ringR -= unplayed;
        }
    }
    g_inHead = g_inTail = g_inCnt = 0;
    this->audOutOpen = false;
}

bool Audio::newSong(long rate, int ch, Format) {
    std::scoped_lock<std::mutex> mtx(this->mutex);
    this->closeAudoutLocked();
    g_ringW = g_ringR = 0;
    this->srcRate = (rate > 0) ? rate : OUT_RATE;
    this->channels = (ch >= 1 && ch <= 8) ? ch : 2;
    this->rsPos = 0.0;
    this->rsLast[0] = this->rsLast[1] = 0;
    this->rsHasLast = false;
    this->sampleOffset = 0;
    this->playedOutFrames48k = 0;
    this->sourceEof = false;
    this->status_ = Status::Playing;
    this->action = Status::Playing;
    return true;
}

bool Audio::bufferAvailable() {
    std::scoped_lock<std::mutex> mtx(this->mutex);
    return ringFree() >= 16384;
}

size_t Audio::bufferSize() {
    return static_cast<size_t>(4096 * (this->channels > 0 ? this->channels : 2)) * sizeof(int16_t);
}

void Audio::markSourceDone() {
    this->sourceEof = true;
}

void Audio::addBuffer(uint8_t * buf, size_t sz) {
    if (!buf || sz == 0) return;
    std::scoped_lock<std::mutex> mtx(this->mutex);
    int ch = this->channels > 0 ? this->channels : 2;
    int inFrames = static_cast<int>(sz / (static_cast<size_t>(ch) * sizeof(int16_t)));
    if (inFrames <= 0) return;

    const int16_t * src = reinterpret_cast<const int16_t *>(buf);
    double step = static_cast<double>(this->srcRate > 0 ? this->srcRate : OUT_RATE) / static_cast<double>(OUT_RATE);
    double limit = static_cast<double>(inFrames - 1);

    while (this->rsPos < limit && ringFree() > 0) {
        int i0 = static_cast<int>(std::floor(this->rsPos));
        if (i0 < -1) {
            this->rsPos += step;
            continue;
        }
        if (i0 < 0 && !this->rsHasLast) i0 = 0;
        double frac = this->rsPos - std::floor(this->rsPos);
        if (frac < 0.0) frac = 0.0;
        if (frac > 1.0) frac = 1.0;
        int i1 = i0 + 1;
        if (i1 >= inFrames) break;

        const int16_t * p0 = (i0 >= 0) ? (src + static_cast<size_t>(i0) * ch) : nullptr;
        const int16_t * p1 = src + static_cast<size_t>(i1) * ch;
        for (int c = 0; c < 2; c++) {
            int16_t s0 = p0 ? downmixSample(p0, ch, c) : this->rsLast[c];
            int16_t s1 = downmixSample(p1, ch, c);
            double v = static_cast<double>(s0) + (static_cast<double>(s1) - static_cast<double>(s0)) * frac;
            int iv = static_cast<int>(std::lrint(v));
            if (iv > 32767) iv = 32767;
            if (iv < -32768) iv = -32768;
            g_ring[(g_ringW % RING_FRAMES) * 2 + c] = static_cast<int16_t>(iv);
        }
        g_ringW++;
        this->rsPos += step;
    }

    const int16_t * plast = src + static_cast<size_t>(inFrames - 1) * ch;
    this->rsLast[0] = downmixSample(plast, ch, 0);
    this->rsLast[1] = downmixSample(plast, ch, 1);
    this->rsHasLast = true;
    this->rsPos -= static_cast<double>(inFrames);
}

void Audio::resume() {
    this->action = Status::Playing;
    if (this->status_ == Status::Paused) {
        this->status_ = Status::Playing;
    }
}

void Audio::pause() {
    this->action = Status::Paused;
    if (this->status_ == Status::Playing) {
        this->status_ = Status::Paused;
    }
}

void Audio::stop() {
    std::scoped_lock<std::mutex> mtx(this->mutex);
    this->status_ = Status::Stopped;
    this->action = Status::Stopped;
    this->closeAudoutLocked();
    g_ringW = g_ringR = 0;
    this->rsPos = 0.0;
    this->rsLast[0] = this->rsLast[1] = 0;
    this->rsHasLast = false;
    this->sourceEof = false;
}

bool Audio::waitUntilAudoutReleased(int timeoutMs) {
    for (int i = 0; i < timeoutMs; i += 5) {
        if (!this->audOutOpen) return true;
        svcSleepThread(5000000ULL);
    }
    return !this->audOutOpen;
}

Audio::Status Audio::status() {
    return this->status_;
}

int Audio::samplesPlayed() {
    uint64_t out48k = this->playedOutFrames48k.load();
    uint64_t srcFrames = static_cast<uint64_t>(
        static_cast<double>(out48k) * static_cast<double>(this->srcRate > 0 ? this->srcRate : OUT_RATE) / static_cast<double>(OUT_RATE)
    );
    return this->sampleOffset.load() + static_cast<int>(srcFrames);
}

void Audio::setSamplesPlayed(int s) {
    this->sampleOffset = s;
    this->playedOutFrames48k = 0;
    std::scoped_lock<std::mutex> mtx(this->mutex);
    g_ringW = g_ringR = 0;
    this->rsPos = 0.0;
    this->rsLast[0] = this->rsLast[1] = 0;
    this->rsHasLast = false;
    this->sourceEof = false;
}

double Audio::volume() {
    return this->vol;
}

void Audio::setVolume(double v) {
    if (v < 0.0) v = 0.0;
    if (v > 100.0) v = 100.0;
    this->vol = v;
}

void Audio::process() {
    while (!this->exit_) {
        Status st = this->status_.load();
        Status act = this->action.load();

        if (act == Status::Paused && st == Status::Playing) {
            this->status_ = Status::Paused;
            st = Status::Paused;
        } else if (act == Status::Playing && st == Status::Paused) {
            this->status_ = Status::Playing;
            st = Status::Playing;
        }

        if (st != Status::Playing) {
            if (g_audInited) {
                std::scoped_lock<std::mutex> mtx(this->mutex);
                this->closeAudoutLocked();
            }
            svcSleepThread(15000000ULL);
            continue;
        }

        // Open audout on demand only when actively Playing
        if (!g_audInited) {
            Result rc = audoutInitialize();
            if (R_SUCCEEDED(rc)) {
                rc = audoutStartAudioOut();
                if (R_FAILED(rc)) {
                    audoutExit();
                } else {
                    g_audInited = true;
                    g_audStarted = true;
                    g_inHead = g_inTail = g_inCnt = g_nextBuf = 0;
                    this->audOutOpen = true;
                    NX::Fs::setHighPriority(true);
                }
            }
            if (!g_audInited) {
                svcSleepThread(30000000ULL);
                continue;
            }
        }

        // Reclaim finished buffers
        while (g_inCnt > 0) {
            AudioOutBuffer * rel = nullptr;
            u32 relCnt = 0;
            u64 waitNs = (g_inCnt >= AUD_NUM_BUFS) ? 15000000ULL : 0ULL;
            Result wr = audoutWaitPlayFinish(&rel, &relCnt, waitNs);
            if (R_FAILED(wr) || relCnt == 0) break;
            for (u32 i = 0; i < relCnt && g_inCnt > 0; i++) {
                int bi = g_inflight[g_inHead];
                this->playedOutFrames48k += g_audBufFrames[bi];
                g_inHead = (g_inHead + 1) % AUD_NUM_BUFS;
                g_inCnt--;
            }
            if (g_inCnt < AUD_NUM_BUFS) break;
        }

        if (g_inCnt >= AUD_NUM_BUFS) {
            continue;
        }

        int b = g_nextBuf;
        int16_t * dst = g_audPcm[b];
        int want = 0;
        bool eofNow = false;
        double volScale = this->vol.load() / 100.0;

        {
            std::scoped_lock<std::mutex> mtx(this->mutex);
            if (this->status_ != Status::Playing) continue;
            uint64_t avail = ringUsed();
            want = AUD_BUF_FRAMES;
            if (static_cast<uint64_t>(want) > avail) want = static_cast<int>(avail);
            for (int i = 0; i < want; i++) {
                uint64_t idx = g_ringR % RING_FRAMES;
                dst[i * 2 + 0] = static_cast<int16_t>(g_ring[idx * 2 + 0] * volScale);
                dst[i * 2 + 1] = static_cast<int16_t>(g_ring[idx * 2 + 1] * volScale);
                g_ringR++;
            }
            eofNow = (this->sourceEof && ringUsed() == 0);
        }

        if (want <= 0) {
            if (eofNow) {
                while (g_inCnt > 0 && !this->exit_ && this->status_ == Status::Playing) {
                    AudioOutBuffer * rel = nullptr;
                    u32 relCnt = 0;
                    if (R_FAILED(audoutWaitPlayFinish(&rel, &relCnt, 15000000ULL)) || relCnt == 0) continue;
                    for (u32 i = 0; i < relCnt && g_inCnt > 0; i++) {
                        int bi = g_inflight[g_inHead];
                        this->playedOutFrames48k += g_audBufFrames[bi];
                        g_inHead = (g_inHead + 1) % AUD_NUM_BUFS;
                        g_inCnt--;
                    }
                }
                if (g_inCnt == 0 && this->status_ == Status::Playing) {
                    std::scoped_lock<std::mutex> mtx(this->mutex);
                    this->status_ = Status::Stopped;
                    this->action = Status::Stopped;
                    this->closeAudoutLocked();
                }
            } else {
                svcSleepThread(3000000ULL);
            }
            continue;
        }

        if (want < AUD_BUF_FRAMES) {
            std::memset(dst + want * 2, 0, static_cast<size_t>(AUD_BUF_FRAMES - want) * 2 * sizeof(int16_t));
        }

        std::memset(&g_audBuf[b], 0, sizeof(AudioOutBuffer));
        g_audBuf[b].buffer      = dst;
        g_audBuf[b].buffer_size = AUD_BUF_BYTES;
        g_audBuf[b].data_size   = AUD_BUF_BYTES;
        g_audBuf[b].data_offset = 0;
        g_audBufFrames[b]       = static_cast<uint32_t>(want);

        if (R_SUCCEEDED(audoutAppendAudioOutBuffer(&g_audBuf[b]))) {
            g_inflight[g_inTail] = b;
            g_inTail = (g_inTail + 1) % AUD_NUM_BUFS;
            g_inCnt++;
            g_nextBuf = (b + 1) % AUD_NUM_BUFS;
        } else {
            std::scoped_lock<std::mutex> mtx(this->mutex);
            this->closeAudoutLocked();
            svcSleepThread(25000000ULL);
        }
    }

    std::scoped_lock<std::mutex> mtx(this->mutex);
    this->closeAudoutLocked();
}

Audio::~Audio() {
    std::scoped_lock<std::mutex> mtx(this->mutex);
    this->closeAudoutLocked();
    instance = nullptr;
}
