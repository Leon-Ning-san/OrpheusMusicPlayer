#include <cctype>
#include "source/Factory.hpp"
#include "source/Unified.hpp"
#include "utils/FS.hpp"

namespace Source {
    Source * Factory::getSource(const std::string & path) {
        std::string ext = Utils::Fs::getExtension(path);
        for (char & c : ext) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }

        if (ext == ".mp3" || ext == ".flac" || ext == ".wav" || ext == ".wave" ||
            ext == ".ogg" || ext == ".aiff" || ext == ".aif" || ext == ".aifc") {
            return new Unified(path);
        }

        return nullptr;
    }
};
