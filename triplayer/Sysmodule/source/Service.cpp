#include "Config.hpp"
#include "Database.hpp"
#include "decode.h"
#include "ipc/TriPlayer.hpp"
#include "nx/Audio.hpp"
#include "nx/NX.hpp"
#include "Paths.hpp"
#include "PlayQueue.hpp"
#include "Service.hpp"
#include "source/Factory.hpp"
#include "utils/FS.hpp"

#include <cstring>
#include <dirent.h>
#include <sys/stat.h>

#define DB_TEST_INTERVAL 2
#define POLL_INTERVAL 10
#define PREV_WAIT 2
#define SUBQUEUE_MAX_SIZE 5000
#define PATH_QUEUE_MAX 512

MainService::MainService() {
    this->audio = Audio::getInstance();
    this->combosUpdated = false;
    this->dbLocked = false;
    this->exit_ = false;
    this->muteLevel = 0.0;
    this->pressTime = std::time(nullptr);
    this->queue = new PlayQueue();
    this->repeatMode = RepeatMode::Off;
    this->seekTo = -1.0;
    this->seekSecTarget = -1.0;
    this->source = nullptr;
    this->songAction = SongAction::Nothing;

    this->pathQueueIdx = -1;
    this->usePathMode = false;
    this->pathShuffled = false;
    this->pendingStartSec = 0.0;
    this->rngState = 0x2468ACE1u;

    this->cfg = new Config(Path::Sys::ConfigFile);
    this->updateConfig();

    this->ipcServer = new Ipc::Server("tri", 4);
    this->ipcServer->setRequestHandler([this](Ipc::Request * r) -> uint32_t {
        return static_cast<uint32_t>(this->commandThread(r));
    });

    this->db = new Database();
}

void MainService::updateConfig() {
    Log::setLogLevel(this->cfg->logLevel());
    this->watchGpio = this->cfg->pauseOnUnplug();
    this->watchHid = this->cfg->keyComboEnabled();
    this->watchSleep = this->cfg->pauseOnSleep();

    std::scoped_lock<std::shared_mutex> cMtx(this->cMutex);
    this->comboNextString = this->cfg->keyComboNext();
    this->comboPlayString = this->cfg->keyComboPlay();
    this->comboPrevString = this->cfg->keyComboPrev();
    this->combosUpdated = true;
}

uint32_t MainService::nextRand() {
    this->rngState ^= this->rngState << 13;
    this->rngState ^= this->rngState >> 17;
    this->rngState ^= this->rngState << 5;
    if (this->rngState == 0) this->rngState = 0x9E3779B9u;
    return this->rngState;
}

void MainService::extractTitleFromPath(const std::string & path, std::string & outTitle, std::string & outArtist) {
    outArtist.clear();
    size_t slash = path.find_last_of('/');
    std::string base = (slash != std::string::npos) ? path.substr(slash + 1) : path;
    size_t dot = base.find_last_of('.');
    if (dot != std::string::npos && dot > 0) {
        base = base.substr(0, dot);
    }
    size_t dash = base.find(" - ");
    if (dash != std::string::npos && dash > 0 && dash + 3 < base.size()) {
        outArtist = base.substr(0, dash);
        outTitle  = base.substr(dash + 3);
    } else {
        outTitle = base;
    }
}

void MainService::scanDirRecursiveLocked(const char * dirPath, int depth) {
    if (depth > 4 || this->pathQueue.size() >= PATH_QUEUE_MAX) return;
    DIR * d = opendir(dirPath);
    if (!d) return;
    struct dirent * ent;
    while ((ent = readdir(d)) != nullptr && this->pathQueue.size() < PATH_QUEUE_MAX) {
        if (ent->d_name[0] == '.') continue;
        std::string full = std::string(dirPath) + "/" + ent->d_name;
        if (full.size() >= 510) continue;
        struct stat st;
        if (stat(full.c_str(), &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) {
            this->scanDirRecursiveLocked(full.c_str(), depth + 1);
        } else if (S_ISREG(st.st_mode) && dec_is_audio(full.c_str())) {
            this->pathQueue.push_back(full);
        }
    }
    closedir(d);
}

uint32_t MainService::scanMusicRootsLocked() {
    this->pathQueue.clear();
    this->pathQueueIdx = -1;
    static const char * roots[] = {
        "sdmc:/music", "sdmc:/Music", "sdmc:/MUSIC", "sdmc:/Musics",
        "sdmc:/Songs", "sdmc:/Audio", "sdmc:/Playlist", "sdmc:/Downloads",
        "sdmc:/MP3", "sdmc:/FLAC",
        "sdmc:/音乐", "sdmc:/歌曲", "sdmc:/CloudMusic", "sdmc:/QQMusic",
        "sdmc:/switch/music", "sdmc:/switch/Orpheus", "sdmc:/switch/TriPlayer"
    };
    for (size_t i = 0; i < sizeof(roots) / sizeof(roots[0]); i++) {
        this->scanDirRecursiveLocked(roots[i], 0);
        if (this->pathQueue.size() >= PATH_QUEUE_MAX) break;
    }
    if (!this->pathQueue.empty()) {
        this->usePathMode = true;
    }
    return static_cast<uint32_t>(this->pathQueue.size());
}

Ipc::Result MainService::commandThread(Ipc::Request * request) {
    switch (static_cast<Ipc::Command>(request->cmd())) {
        case Ipc::Command::Version:
            request->appendReplyValue(std::string(VER_STRING));
            break;

        case Ipc::Command::Resume: {
            if (this->audio->status() == Audio::Status::Paused) {
                this->audio->resume();
            } else if (this->audio->status() == Audio::Status::Stopped) {
                std::unique_lock<std::shared_mutex> qMtx(this->qMutex);
                if (!this->usePathMode && this->queue->empty()) {
                    if (this->pathQueue.empty()) {
                        this->scanMusicRootsLocked();
                    }
                    if (!this->pathQueue.empty()) {
                        this->usePathMode = true;
                    }
                }
                if (this->usePathMode && !this->pathQueue.empty()) {
                    if (this->pathQueueIdx < 0 || this->pathQueueIdx >= static_cast<int32_t>(this->pathQueue.size())) {
                        this->pathQueueIdx = 0;
                    }
                    this->pendingStartSec = 0.0;
                    this->songAction = SongAction::Replay;
                } else if (!this->usePathMode && !this->queue->empty()) {
                    this->songAction = SongAction::Replay;
                }
            }
            break;
        }

        case Ipc::Command::Pause: {
            this->audio->pause();
            break;
        }

        case Ipc::Command::Previous:
            if ((std::time(nullptr) - this->pressTime) < PREV_WAIT) {
                this->songAction = SongAction::Previous;
            } else {
                this->songAction = SongAction::Replay;
            }
            this->pressTime = std::time(nullptr);
            break;

        case Ipc::Command::Next:
            this->songAction = SongAction::Next;
            this->pressTime = std::time(nullptr);
            break;

        case Ipc::Command::GetVolume:
            request->appendReplyValue(this->audio->volume());
            break;

        case Ipc::Command::SetVolume: {
            double vol;
            Ipc::Result rc = request->readRequestValue(vol);
            if (rc != Ipc::Result::Ok || vol < 0.0 || vol > 100.0) {
                return Ipc::Result::BadInput;
            }
            this->audio->setVolume(vol);
            break;
        }

        case Ipc::Command::Mute: {
            double vol = this->audio->volume();
            if (vol > 0.0) {
                this->muteLevel = vol;
                this->audio->setVolume(0);
            }
            break;
        }

        case Ipc::Command::Unmute: {
            if (this->muteLevel > 0.0) {
                this->audio->setVolume(this->muteLevel);
                this->muteLevel = 0.0;
            }
            double vol = this->audio->volume();
            request->appendReplyValue(vol);
            break;
        }

        case Ipc::Command::GetSubQueue: {
            std::unique_lock<std::shared_mutex> mtx(this->sqMutex);
            if (this->subQueue.empty()) {
                size_t zero = 0;
                request->appendReplyValue(zero);
                break;
            }
            size_t index = 0, count = 0;
            Ipc::Result rc = request->readRequestValue(index);
            if (rc != Ipc::Result::Ok) return rc;
            rc = request->readRequestValue(count);
            if (rc != Ipc::Result::Ok) return rc;
            if (count == 0 || index >= this->subQueue.size()) {
                size_t zero = 0;
                request->appendReplyValue(zero);
                break;
            }
            size_t max = (count > this->subQueue.size() - index ? this->subQueue.size() - index : count);
            for (size_t i = 0; i < max; i++) {
                request->appendReplyData(this->subQueue[index + i]);
            }
            request->appendReplyValue(max);
            break;
        }

        case Ipc::Command::SkipSubQueueSongs: {
            size_t count = 0;
            Ipc::Result rc = request->readRequestValue(count);
            if (rc != Ipc::Result::Ok) return rc;
            size_t skipped = 0;
            std::unique_lock<std::shared_mutex> mtx(this->sqMutex);
            while (skipped < count && !this->subQueue.empty()) {
                this->subQueue.pop_front();
                skipped++;
            }
            this->songAction = SongAction::Next;
            request->appendReplyValue(skipped);
            break;
        }

        case Ipc::Command::SubQueueSize: {
            std::shared_lock<std::shared_mutex> mtx(this->sqMutex);
            request->appendReplyValue(this->subQueue.size());
            break;
        }

        case Ipc::Command::AddToSubQueue: {
            SongID id;
            Ipc::Result rc = request->readRequestValue(id);
            if (rc != Ipc::Result::Ok) return rc;
            std::unique_lock<std::shared_mutex> mtx(this->sqMutex);
            if (this->subQueue.size() < SUBQUEUE_MAX_SIZE) {
                this->subQueue.push_back(id);
                mtx.unlock();
                std::shared_lock<std::shared_mutex> qMtx(this->qMutex);
                if (this->queue->currentID() == -1 && !this->usePathMode) {
                    this->songAction = SongAction::Next;
                }
            } else {
                return Ipc::Result::SubQueueFull;
            }
            break;
        }

        case Ipc::Command::RemoveFromSubQueue: {
            size_t index = 0;
            Ipc::Result rc = request->readRequestValue(index);
            if (rc != Ipc::Result::Ok) return rc;
            std::unique_lock<std::shared_mutex> mtx(this->sqMutex);
            if (!this->subQueue.empty()) {
                if (index >= this->subQueue.size()) index = this->subQueue.size() - 1;
                this->subQueue.erase(this->subQueue.begin() + index);
            }
            break;
        }

        case Ipc::Command::QueueIdx: {
            std::shared_lock<std::shared_mutex> mtx(this->qMutex);
            size_t idx = this->usePathMode
                ? (this->pathQueueIdx >= 0 ? static_cast<size_t>(this->pathQueueIdx) : 0)
                : this->queue->currentIdx();
            request->appendReplyValue(idx);
            break;
        }

        case Ipc::Command::SetQueueIdx: {
            size_t pos = 0;
            Ipc::Result rc = request->readRequestValue(pos);
            if (rc != Ipc::Result::Ok) return rc;
            std::unique_lock<std::shared_mutex> mtx(this->qMutex);
            if (this->usePathMode) {
                if (!this->pathQueue.empty()) {
                    if (pos >= this->pathQueue.size()) pos = this->pathQueue.size() - 1;
                    this->pathQueueIdx = static_cast<int32_t>(pos);
                    this->pendingStartSec = 0.0;
                    this->songAction = SongAction::Replay;
                    request->appendReplyValue(pos);
                } else {
                    size_t zero = 0;
                    request->appendReplyValue(zero);
                }
            } else {
                this->queue->setIdx(pos);
                this->songAction = SongAction::Replay;
                request->appendReplyValue(this->queue->currentIdx());
            }
            break;
        }

        case Ipc::Command::QueueSize: {
            std::shared_lock<std::shared_mutex> mtx(this->qMutex);
            size_t sz = this->usePathMode ? this->pathQueue.size() : this->queue->size();
            request->appendReplyValue(sz);
            break;
        }

        case Ipc::Command::RemoveFromQueue: {
            size_t pos = 0;
            Ipc::Result rc = request->readRequestValue(pos);
            if (rc != Ipc::Result::Ok) return rc;
            std::unique_lock<std::shared_mutex> mtx(this->qMutex);
            if (this->usePathMode) {
                if (pos >= this->pathQueue.size()) return Ipc::Result::BadInput;
                this->pathQueue.erase(this->pathQueue.begin() + pos);
            } else if (!this->queue->removeID(pos)) {
                return Ipc::Result::BadInput;
            }
            break;
        }

        case Ipc::Command::GetQueue: {
            std::unique_lock<std::shared_mutex> mtx(this->qMutex);
            if (this->queue->empty()) {
                size_t zero = 0;
                request->appendReplyValue(zero);
                break;
            }
            size_t index = 0, count = 0;
            Ipc::Result rc = request->readRequestValue(index);
            if (rc != Ipc::Result::Ok) return rc;
            rc = request->readRequestValue(count);
            if (rc != Ipc::Result::Ok) return rc;
            if (count == 0 || index >= this->queue->size()) {
                size_t zero = 0;
                request->appendReplyValue(zero);
                break;
            }
            size_t max = (count > this->queue->size() - index ? this->queue->size() - index : count);
            for (size_t i = 0; i < max; i++) {
                request->appendReplyData(this->queue->IDatPosition(index + i));
            }
            request->appendReplyValue(max);
            break;
        }

        case Ipc::Command::SetQueue: {
            std::unique_lock<std::shared_mutex> sqMtx(this->sqMutex);
            this->subQueue.clear();
            sqMtx.unlock();

            std::unique_lock<std::shared_mutex> mtx(this->qMutex);
            this->usePathMode = false;
            this->queue->clear();
            while (true) {
                SongID id;
                Ipc::Result rc = request->readRequestData(id);
                if (rc != Ipc::Result::Ok) break;
                this->queue->addID(id, this->queue->size());
            }
            request->appendReplyValue(this->queue->size());
            break;
        }

        case Ipc::Command::GetRepeat: {
            TriPlayer::Repeat rm = TriPlayer::Repeat::Off;
            switch (this->repeatMode) {
                case RepeatMode::Off: rm = TriPlayer::Repeat::Off; break;
                case RepeatMode::One: rm = TriPlayer::Repeat::One; break;
                case RepeatMode::All: rm = TriPlayer::Repeat::All; break;
            }
            request->appendReplyValue(rm);
            break;
        }

        case Ipc::Command::SetRepeat: {
            TriPlayer::Repeat rm;
            Ipc::Result rc = request->readRequestValue(rm);
            if (rc != Ipc::Result::Ok) return rc;
            switch (rm) {
                case TriPlayer::Repeat::Off: this->repeatMode = RepeatMode::Off; break;
                case TriPlayer::Repeat::One: this->repeatMode = RepeatMode::One; break;
                case TriPlayer::Repeat::All: this->repeatMode = RepeatMode::All; break;
            }
            break;
        }

        case Ipc::Command::GetShuffle: {
            std::shared_lock<std::shared_mutex> mtx(this->qMutex);
            bool sh = this->usePathMode ? this->pathShuffled : this->queue->isShuffled();
            request->appendReplyValue(sh ? TriPlayer::Shuffle::On : TriPlayer::Shuffle::Off);
            break;
        }

        case Ipc::Command::SetShuffle: {
            TriPlayer::Shuffle sm;
            Ipc::Result rc = request->readRequestValue(sm);
            if (rc != Ipc::Result::Ok) return rc;
            std::unique_lock<std::shared_mutex> mtx(this->qMutex);
            this->pathShuffled = (sm == TriPlayer::Shuffle::On);
            if (!this->usePathMode) {
                if (sm == TriPlayer::Shuffle::Off) this->queue->unshuffle();
                else this->queue->shuffle();
            }
            break;
        }

        case Ipc::Command::GetSong: {
            std::shared_lock<std::shared_mutex> mtx(this->qMutex);
            int id = this->usePathMode ? -1 : this->queue->currentID();
            request->appendReplyValue(id);
            break;
        }

        case Ipc::Command::GetStatus: {
            TriPlayer::Status s = TriPlayer::Status::Stopped;
            if (this->seekTo >= 0 || this->seekSecTarget >= 0) {
                s = TriPlayer::Status::Playing;
            } else {
                switch (this->audio->status()) {
                    case Audio::Status::Playing: s = TriPlayer::Status::Playing; break;
                    case Audio::Status::Paused:  s = TriPlayer::Status::Paused;  break;
                    case Audio::Status::Stopped: s = TriPlayer::Status::Stopped; break;
                }
            }
            request->appendReplyValue(s);
            break;
        }

        case Ipc::Command::GetPosition: {
            double pos = 100.0 * this->seekTo;
            if (pos < 0) {
                std::shared_lock<std::shared_mutex> mtx(this->sMutex);
                if (this->source == nullptr || this->source->totalSamples() <= 0) {
                    pos = 0.0;
                } else {
                    pos = 100.0 * (static_cast<double>(this->audio->samplesPlayed()) / static_cast<double>(this->source->totalSamples()));
                    if (pos < 0.0) pos = 0.0;
                    if (pos > 100.0) pos = 100.0;
                }
            }
            request->appendReplyValue(pos);
            break;
        }

        case Ipc::Command::SetPosition: {
            double pos = 0.0;
            Ipc::Result rc = request->readRequestValue(pos);
            if (rc != Ipc::Result::Ok) return rc;
            if (pos < 0.0) pos = 0.0;
            if (pos > 100.0) pos = 100.0;
            pos /= 100.0;
            this->seekTo = pos;
            request->appendReplyValue(pos);
            break;
        }

        case Ipc::Command::GetPlayingFrom: {
            std::shared_lock<std::shared_mutex> mtx(this->qMutex);
            request->appendReplyData(this->playingFrom);
            break;
        }

        case Ipc::Command::SetPlayingFrom: {
            std::string str;
            Ipc::Result rc = request->readRequestData(str);
            if (rc != Ipc::Result::Ok) return rc;
            std::unique_lock<std::shared_mutex> mtx(this->qMutex);
            this->playingFrom = str.substr(0, (str.length() > 100) ? 100 : str.length());
            break;
        }

        case Ipc::Command::RequestDBLock: {
            std::scoped_lock<std::mutex> mtx(this->dbMutex);
            this->db->close();
            this->dbLocked = true;
            break;
        }

        case Ipc::Command::ReleaseDBLock:
            this->dbLocked = false;
            break;

        case Ipc::Command::ReloadConfig:
            this->updateConfig();
            break;

        case Ipc::Command::Reset: {
            std::scoped_lock<std::shared_mutex> sMtx(this->sMutex);
            std::scoped_lock<std::shared_mutex> sqMtx(this->sqMutex);
            std::scoped_lock<std::shared_mutex> qMtx(this->qMutex);
            std::scoped_lock<std::mutex> mtx(this->dbMutex);

            this->db->close();
            this->audio->stop();
            this->queue->clear();
            this->subQueue.clear();
            this->pathQueue.clear();
            this->pathQueueIdx = -1;
            this->usePathMode = false;
            this->curPath.clear();
            this->curTitle.clear();
            this->curArtist.clear();
            delete this->source;
            this->source = nullptr;

            request->appendReplyValue(std::string(VER_STRING));
            break;
        }

        case Ipc::Command::Quit:
            this->exit_ = true;
            break;

        // ---- Extended path-based IPC for Orpheus.nro + DB-free Overlay ----
        case Ipc::Command::PlayPath: {
            double startSec = 0.0;
            request->readRequestValue(startSec);
            const auto & buf = request->getRequestBuffer();
            if (buf.empty()) return Ipc::Result::BadInput;
            std::string p(reinterpret_cast<const char *>(buf.data()), strnlen(reinterpret_cast<const char *>(buf.data()), buf.size()));
            if (p.empty()) return Ipc::Result::BadInput;

            std::unique_lock<std::shared_mutex> qMtx(this->qMutex);
            this->usePathMode = true;
            this->pathQueue.clear();
            this->pathQueue.push_back(p);
            this->pathQueueIdx = 0;
            this->pendingStartSec = startSec;
            this->songAction = SongAction::Replay;
            break;
        }

        case Ipc::Command::ClearPathQueue: {
            std::unique_lock<std::shared_mutex> qMtx(this->qMutex);
            this->usePathMode = true;
            this->pathQueue.clear();
            this->pathQueueIdx = -1;
            break;
        }

        case Ipc::Command::AddPathToQueue: {
            const auto & buf = request->getRequestBuffer();
            if (buf.empty()) return Ipc::Result::BadInput;
            std::string p(reinterpret_cast<const char *>(buf.data()), strnlen(reinterpret_cast<const char *>(buf.data()), buf.size()));
            if (p.empty()) return Ipc::Result::BadInput;
            std::unique_lock<std::shared_mutex> qMtx(this->qMutex);
            this->usePathMode = true;
            if (this->pathQueue.size() < PATH_QUEUE_MAX) {
                this->pathQueue.push_back(p);
            }
            break;
        }

        case Ipc::Command::PlayPathIndex: {
            struct {
                int32_t index;
                uint32_t reserved;
                double startSec;
            } in{0, 0, 0.0};
            if (request->readRequestValue(in) != Ipc::Result::Ok) return Ipc::Result::BadInput;
            std::unique_lock<std::shared_mutex> qMtx(this->qMutex);
            if (in.index < 0 || static_cast<size_t>(in.index) >= this->pathQueue.size()) {
                return Ipc::Result::BadInput;
            }
            this->usePathMode = true;
            this->pathQueueIdx = in.index;
            this->pendingStartSec = in.startSec;
            this->songAction = SongAction::Replay;
            break;
        }

        case Ipc::Command::GetPathMeta: {
            TriPlayer::PathMeta meta;
            std::memset(&meta, 0, sizeof(meta));
            meta.magic = TriPlayer::PATH_META_MAGIC;

            Audio::Status st = this->audio->status();
            meta.status = (st == Audio::Status::Playing) ? 0u :
                          (st == Audio::Status::Paused)  ? 1u : 2u;
            if (this->seekTo >= 0 || this->seekSecTarget >= 0) meta.status = 0u;

            RepeatMode rm = this->repeatMode.load();
            meta.repeat = (rm == RepeatMode::One) ? 1u : (rm == RepeatMode::All ? 2u : 0u);

            {
                std::shared_lock<std::shared_mutex> qMtx(this->qMutex);
                meta.shuffle = (this->usePathMode ? this->pathShuffled : this->queue->isShuffled()) ? 1u : 0u;
                meta.queue_index = this->usePathMode ? this->pathQueueIdx : static_cast<int32_t>(this->queue->currentIdx());
                meta.queue_count = this->usePathMode ? static_cast<uint32_t>(this->pathQueue.size()) : static_cast<uint32_t>(this->queue->size());
                std::snprintf(meta.path, sizeof(meta.path), "%s", this->curPath.c_str());
                std::snprintf(meta.title, sizeof(meta.title), "%s", this->curTitle.c_str());
                std::snprintf(meta.artist, sizeof(meta.artist), "%s", this->curArtist.c_str());
            }

            meta.volume = static_cast<float>(this->audio->volume());
            {
                std::shared_lock<std::shared_mutex> sMtx(this->sMutex);
                if (this->source != nullptr && this->source->sampleRate() > 0) {
                    meta.sample_rate = static_cast<uint32_t>(this->source->sampleRate());
                    meta.channels = static_cast<uint32_t>(this->source->channels());
                    meta.dur_sec = static_cast<double>(this->source->totalSamples()) / static_cast<double>(this->source->sampleRate());
                    meta.pos_sec = static_cast<double>(this->audio->samplesPlayed()) / static_cast<double>(this->source->sampleRate());
                    if (meta.pos_sec < 0.0) meta.pos_sec = 0.0;
                    if (meta.dur_sec > 0.0 && meta.pos_sec > meta.dur_sec) meta.pos_sec = meta.dur_sec;
                }
            }

            request->appendReplyData(meta);
            break;
        }

        case Ipc::Command::ScanMusicDir: {
            std::unique_lock<std::shared_mutex> qMtx(this->qMutex);
            uint32_t cnt = this->scanMusicRootsLocked();
            request->appendReplyValue(cnt);
            break;
        }

        case Ipc::Command::SeekSeconds: {
            double sec = 0.0;
            if (request->readRequestValue(sec) != Ipc::Result::Ok) return Ipc::Result::BadInput;
            if (sec < 0.0) sec = 0.0;
            this->seekSecTarget = sec;
            break;
        }
    }

    return Ipc::Result::Ok;
}

void MainService::exit() {
    this->exit_ = true;
}

void MainService::gpioEventThread() {
    if (!NX::Gpio::prepare()) {
        return;
    }
    while (!this->exit_) {
        if (NX::Gpio::headsetUnplugged() && this->watchGpio) {
            this->audio->pause();
        }
        NX::Thread::sleepMilli(POLL_INTERVAL);
    }
    NX::Gpio::cleanup();
}

void MainService::hidEventThread() {
    // Kept stubbed to avoid #77 R-button interference
}

void MainService::ipcThread() {
    while (!this->exit_) {
        if (!this->ipcServer->process(&this->exit_)) {
            this->exit();
            break;
        }
    }
}

void MainService::playbackThread() {
    while (!this->exit_) {
        std::unique_lock<std::shared_mutex> sMtx(this->sMutex);
        std::unique_lock<std::shared_mutex> sqMtx(this->sqMutex);
        std::unique_lock<std::shared_mutex> qMtx(this->qMutex);

        SongAction act = this->songAction.load();
        if (act != SongAction::Nothing) {
            this->songAction = SongAction::Nothing;

            std::string pathToPlay;
            double startSec = 0.0;

            if (this->usePathMode) {
                if (!this->pathQueue.empty()) {
                    int n = static_cast<int>(this->pathQueue.size());
                    if (act == SongAction::Previous) {
                        if (this->pathShuffled && n > 1) {
                            this->pathQueueIdx = static_cast<int32_t>(this->nextRand() % static_cast<uint32_t>(n));
                        } else if (this->pathQueueIdx > 0) {
                            this->pathQueueIdx--;
                        } else if (this->repeatMode != RepeatMode::Off) {
                            this->pathQueueIdx = n - 1;
                        }
                    } else if (act == SongAction::Next) {
                        if (this->pathShuffled && n > 1) {
                            int nxt = static_cast<int>(this->nextRand() % static_cast<uint32_t>(n));
                            if (nxt == this->pathQueueIdx) nxt = (nxt + 1) % n;
                            this->pathQueueIdx = nxt;
                        } else if (this->pathQueueIdx + 1 < n) {
                            this->pathQueueIdx++;
                        } else if (this->repeatMode == RepeatMode::All) {
                            this->pathQueueIdx = 0;
                        } else {
                            pathToPlay.clear();
                        }
                    }
                    if (act == SongAction::Replay || act == SongAction::Previous ||
                        (act == SongAction::Next && this->pathQueueIdx >= 0 && this->pathQueueIdx < n)) {
                        if (this->pathQueueIdx < 0 || this->pathQueueIdx >= n) this->pathQueueIdx = 0;
                        pathToPlay = this->pathQueue[this->pathQueueIdx];
                        if (act == SongAction::Replay) {
                            startSec = this->pendingStartSec;
                            this->pendingStartSec = 0.0;
                        }
                    }
                }
            } else if (!(this->queue->empty() && this->subQueue.empty())) {
                switch (act) {
                    case SongAction::Previous:
                        if (this->repeatMode != RepeatMode::Off && this->queue->currentIdx() == 0) {
                            this->queue->setIdx(this->queue->size());
                        } else {
                            this->queue->decrementIdx();
                        }
                        this->repeatMode = (this->repeatMode != RepeatMode::Off ? RepeatMode::All : RepeatMode::Off);
                        break;

                    case SongAction::Next:
                        if (this->repeatMode != RepeatMode::Off && (this->queue->currentIdx() == this->queue->size() - 1) && this->subQueue.empty()) {
                            this->queue->setIdx(0);
                        } else {
                            if (!this->subQueue.empty()) {
                                this->queue->addID(this->subQueue.front(), this->queue->currentIdx() + 1);
                                this->subQueue.pop_front();
                            }
                            this->queue->incrementIdx();
                        }
                        this->repeatMode = (this->repeatMode != RepeatMode::Off ? RepeatMode::All : RepeatMode::Off);
                        break;

                    default:
                        break;
                }

                std::unique_lock<std::mutex> mtx(this->dbMutex);
                std::chrono::steady_clock::time_point last = std::chrono::steady_clock::now();
                while (this->dbLocked && !this->exit_) {
                    NX::Thread::sleepMilli(50);
                    auto now = std::chrono::steady_clock::now();
                    if (std::chrono::duration_cast<std::chrono::duration<double>>(now - last).count() > DB_TEST_INTERVAL) {
                        if (Utils::Fs::fileAccessible(Path::Common::DatabaseFile)) {
                            this->dbLocked = false;
                        }
                        last = now;
                    }
                }
                if (this->db->openReadOnly()) {
                    pathToPlay = this->db->getPathForID(this->queue->currentID());
                }
                mtx.unlock();
            }

            if (!pathToPlay.empty()) {
                this->curPath = pathToPlay;
                this->extractTitleFromPath(pathToPlay, this->curTitle, this->curArtist);

                delete this->source;
                this->source = Source::Factory::getSource(pathToPlay);
                if (this->source != nullptr && this->source->valid()) {
                    this->audio->newSong(this->source->sampleRate(), this->source->channels(), this->source->format());
                    if (startSec > 0.2 && this->source->sampleRate() > 0) {
                        size_t targetSample = static_cast<size_t>(startSec * static_cast<double>(this->source->sampleRate()));
                        if (targetSample < static_cast<size_t>(this->source->totalSamples())) {
                            this->source->seek(targetSample);
                            this->audio->setSamplesPlayed(static_cast<int>(this->source->tell()));
                        }
                    }
                } else {
                    delete this->source;
                    this->source = nullptr;
                }
            }
        }

        qMtx.unlock();
        sqMtx.unlock();

        bool sleep = true;
        if (this->source != nullptr) {
            sleep = false;

            double reqSec = this->seekSecTarget.load();
            if (this->source->valid() && reqSec >= 0.0) {
                this->audio->stop();
                size_t targetSample = static_cast<size_t>(reqSec * static_cast<double>(this->source->sampleRate()));
                if (this->source->totalSamples() > 0 && targetSample >= static_cast<size_t>(this->source->totalSamples())) {
                    targetSample = static_cast<size_t>(this->source->totalSamples() - 1);
                }
                this->source->seek(targetSample);
                this->audio->setSamplesPlayed(static_cast<int>(this->source->tell()));
                this->audio->resume();
                this->audio->newSong(this->source->sampleRate(), this->source->channels(), this->source->format());
                this->audio->setSamplesPlayed(static_cast<int>(this->source->tell()));
                this->seekSecTarget = -1.0;
            }

            double reqFrac = this->seekTo.load();
            if (this->source->valid() && reqFrac >= 0.0) {
                this->audio->stop();
                size_t targetSample = static_cast<size_t>(reqFrac * static_cast<double>(this->source->totalSamples()));
                this->source->seek(targetSample);
                this->audio->newSong(this->source->sampleRate(), this->source->channels(), this->source->format());
                this->audio->setSamplesPlayed(static_cast<int>(this->source->tell()));
                this->seekTo = -1.0;
            }

            if (this->source->valid() && !this->source->done()) {
                if (this->audio->status() == Audio::Status::Paused) {
                    sMtx.unlock();
                    NX::Thread::sleepMilli(20);
                    continue;
                }
                size_t bsz = this->audio->bufferSize();
                uint8_t * buf = new uint8_t[bsz];
                size_t dec = this->source->decode(buf, bsz);
                if (dec == 0 || this->source->done()) {
                    this->audio->markSourceDone();
                }
                sMtx.unlock();

                if (dec > 0) {
                    while (this->songAction == SongAction::Nothing && this->seekTo < 0 && this->seekSecTarget < 0 && !this->exit_) {
                        if (this->audio->bufferAvailable()) {
                            this->audio->addBuffer(buf, dec);
                            break;
                        } else {
                            NX::Thread::sleepMilli((this->audio->status() == Audio::Status::Paused ? 20 : 5));
                        }
                    }
                }
                delete[] buf;
            } else if (this->source->valid() && this->source->done() && this->audio->status() != Audio::Status::Stopped) {
                this->audio->markSourceDone();
                sMtx.unlock();
                sleep = true;
            } else {
                sqMtx.lock();
                qMtx.lock();

                bool canRepeatOne = (this->repeatMode == RepeatMode::One && this->source->valid());
                bool atEnd = this->usePathMode
                    ? (this->pathQueueIdx >= static_cast<int32_t>(this->pathQueue.size()) - 1 && !this->pathShuffled)
                    : (this->queue->currentIdx() >= this->queue->size() - 1 && this->subQueue.empty());

                if (canRepeatOne) {
                    this->songAction = SongAction::Replay;
                } else if (atEnd && this->repeatMode == RepeatMode::Off) {
                    this->songAction = SongAction::Nothing;
                    delete this->source;
                    this->source = nullptr;
                } else {
                    this->songAction = SongAction::Next;
                }

                qMtx.unlock();
                sqMtx.unlock();

                if (this->songAction == SongAction::Nothing) {
                    sleep = true;
                }
            }
        }

        if (sleep) {
            NX::Thread::sleepMilli(40);
        }
    }
}

void MainService::sleepEventThread() {
    if (!NX::Psc::prepare()) {
        return;
    }

    NX::Psc::setSleepFunc([this]() {
        if (this->watchSleep && this->audio->status() == Audio::Status::Playing) {
            this->audio->pause();
            this->audio->waitUntilAudoutReleased(150);
        }
    });

    while (!this->exit_) {
        NX::Psc::monitor(POLL_INTERVAL);
    }

    NX::Psc::cleanup();
}

MainService::~MainService() {
    delete this->cfg;
    delete this->db;
    delete this->ipcServer;
    delete this->queue;
    delete this->source;
}
