#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <array>
#include "Log.hpp"
#include <string>
#include <unordered_map>

// Self-contained INI reader (removes external minIni submodule dependency)
class Config {
    private:
        std::unordered_map<std::string, std::string> entries;
        bool validFile;

        std::string getString(const std::string & section, const std::string & key, const std::string & def) const;
        bool getBool(const std::string & section, const std::string & key, bool def) const;

    public:
        explicit Config(const std::string & path);

        int version();

        bool keyComboEnabled();
        std::string keyComboNext();
        std::string keyComboPlay();
        std::string keyComboPrev();

        Log::Level logLevel();

        bool pauseOnSleep();
        bool pauseOnUnplug();

        bool MP3AccurateSeek();
        std::array<float, 32> MP3Equalizer();

        ~Config();
};

#endif
