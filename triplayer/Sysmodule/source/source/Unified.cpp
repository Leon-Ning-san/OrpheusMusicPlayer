#include "source/Unified.hpp"
#include "Types.hpp"
#include <cstring>

namespace Source {
    Unified::Unified(const std::string & path) : Source() {
        std::memset(&this->dec, 0, sizeof(this->dec));
        this->opened = false;
        this->curSample = 0;
        this->valid_ = false;
        this->done_  = false;
        this->format_ = Format::Int16;

        if (dec_open(&this->dec, path.c_str()) == 0 &&
            this->dec.channels >= 1 && this->dec.channels <= 8 && this->dec.rate > 0) {
            this->opened = true;
            this->valid_ = true;
            this->channels_ = static_cast<int>(this->dec.channels);
            this->sampleRate_ = static_cast<long>(this->dec.rate);
            this->totalSamples_ = (this->dec.total_frames > 0) ? static_cast<int>(this->dec.total_frames) : 1;
        }
    }

    size_t Unified::decode(unsigned char * buf, size_t sz) {
        if (!this->valid_ || !this->opened || !buf || sz == 0) return 0;
        int ch = this->channels_ > 0 ? this->channels_ : 2;
        int want = static_cast<int>(sz / (static_cast<size_t>(ch) * sizeof(int16_t)));
        if (want <= 0) return 0;

        int got = dec_read(&this->dec, reinterpret_cast<int16_t *>(buf), want);
        if (got <= 0) {
            this->done_ = true;
            return 0;
        }
        this->curSample += static_cast<size_t>(got);
        return static_cast<size_t>(got) * static_cast<size_t>(ch) * sizeof(int16_t);
    }

    void Unified::seek(size_t sample) {
        if (!this->valid_ || !this->opened) return;
        if (dec_seek(&this->dec, static_cast<uint64_t>(sample)) == 0) {
            this->curSample = sample;
        }
        this->done_ = false;
    }

    size_t Unified::tell() {
        return this->curSample;
    }

    Unified::~Unified() {
        if (this->opened) {
            dec_close(&this->dec);
            this->opened = false;
        }
    }
};
