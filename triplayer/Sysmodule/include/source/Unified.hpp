#ifndef SOURCE_UNIFIED_HPP
#define SOURCE_UNIFIED_HPP

#include "decode.h"
#include "source/Source.hpp"
#include <string>

namespace Source {
    class Unified : public Source {
        private:
            Decoder dec;
            bool opened;
            size_t curSample;

        public:
            explicit Unified(const std::string & path);
            size_t decode(unsigned char * buf, size_t sz) override;
            void seek(size_t sample) override;
            size_t tell() override;
            ~Unified() override;
    };
};

#endif
