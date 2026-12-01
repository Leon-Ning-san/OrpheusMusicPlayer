#include "Config.hpp"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include "utils/FS.hpp"
#include "sys_config_ini.h"

namespace {
    static std::string trimStr(std::string s) {
        size_t a = 0;
        while (a < s.size() && (std::isspace(static_cast<unsigned char>(s[a])) || s[a] == '\r')) a++;
        size_t b = s.size();
        while (b > a && (std::isspace(static_cast<unsigned char>(s[b - 1])) || s[b - 1] == '\r')) b--;
        return s.substr(a, b - a);
    }
}

Config::Config(const std::string & path) {
    this->validFile = false;
    if (!Utils::Fs::fileExists(path)) {
        std::vector<unsigned char> buf(sys_config_ini_size, 0);
        std::memcpy(buf.data(), sys_config_ini, sys_config_ini_size);
        Utils::Fs::writeFile(path, buf);
    }

    std::vector<unsigned char> data;
    if (!Utils::Fs::readFile(path, data)) {
        return;
    }

    std::string text(data.begin(), data.end());
    std::istringstream iss(text);
    std::string line;
    std::string curSection;
    while (std::getline(iss, line)) {
        line = trimStr(line);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (line.front() == '[' && line.back() == ']') {
            curSection = trimStr(line.substr(1, line.size() - 2));
            continue;
        }
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = trimStr(line.substr(0, eq));
        std::string v = trimStr(line.substr(eq + 1));
        this->entries[curSection + ":" + k] = v;
    }
    this->validFile = true;
}

std::string Config::getString(const std::string & section, const std::string & key, const std::string & def) const {
    auto it = this->entries.find(section + ":" + key);
    if (it == this->entries.end() || it->second.empty()) return def;
    return it->second;
}

bool Config::getBool(const std::string & section, const std::string & key, bool def) const {
    std::string v = this->getString(section, key, "");
    if (v.empty()) return def;
    for (char & c : v) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (v == "yes" || v == "true" || v == "1" || v == "on") return true;
    if (v == "no" || v == "false" || v == "0" || v == "off") return false;
    return def;
}

int Config::version() {
    std::string v = this->getString("Version", "version", "");
    if (v.empty()) return -1;
    char * end = nullptr;
    long parsed = std::strtol(v.c_str(), &end, 10);
    if (end == v.c_str()) return -1;
    return static_cast<int>(parsed);
}

bool Config::keyComboEnabled() {
    return this->getBool("General", "key_combo_enabled", false);
}

std::string Config::keyComboNext() {
    return this->getString("General", "key_combo_next", "L+DRIGHT+RSTICK");
}

std::string Config::keyComboPlay() {
    return this->getString("General", "key_combo_play", "L+DUP+RSTICK");
}

std::string Config::keyComboPrev() {
    return this->getString("General", "key_combo_prev", "L+DLEFT+RSTICK");
}

Log::Level Config::logLevel() {
    std::string level = this->getString("General", "log_level", "Warning");
    if (level == "Info") return Log::Level::Info;
    if (level == "Success") return Log::Level::Success;
    if (level == "Error") return Log::Level::Error;
    if (level == "None") return Log::Level::None;
    return Log::Level::Warning;
}

bool Config::pauseOnSleep() {
    return this->getBool("General", "pause_on_sleep", true);
}

bool Config::pauseOnUnplug() {
    return this->getBool("General", "pause_on_unplug", true);
}

bool Config::MP3AccurateSeek() {
    return this->getBool("MP3", "accurate_seek", false);
}

std::array<float, 32> Config::MP3Equalizer() {
    std::array<float, 32> eq;
    eq.fill(1.0f);
    return eq;
}

Config::~Config() = default;
