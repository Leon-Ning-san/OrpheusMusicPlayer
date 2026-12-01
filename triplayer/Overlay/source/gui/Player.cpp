#include "Database.hpp"
#include "element/Player.hpp"
#include "gui/Player.hpp"
#include "ipc/TriPlayer.hpp"
#include "utils/FS.hpp"

namespace Gui {
    Player::Player(Database * db) {
        this->database = db;
        this->player = nullptr;
        this->currentSongID = -100;
        this->curPosSec = 0.0;
        this->curDurSec = 0.0;
        this->curVol = 85.0;
        this->ticks = 0;
    }

    tsl::elm::Element * Player::createUI() {
        tsl::elm::OverlayFrame * frame = new tsl::elm::OverlayFrame("TriPlayer", "v1.1.1-fixed · Orpheus");

        // Fix #79: Auto-scan music directories if queue is empty on cold boot
        TriPlayer::PathMeta meta;
        if (TriPlayer::getPathMeta(meta) && meta.queue_count == 0 && meta.status == 2) {
            uint32_t scanned = 0;
            TriPlayer::scanMusicDir(scanned);
        }

        this->player = new Element::Player();
        frame->setContent(this->player);

        this->ticks = 100;
        this->update();

        return frame;
    }

    void Player::update() {
        if (this->ticks < 6) {
            this->ticks++;
            return;
        }
        this->ticks = 0;

        int songID = -1;
        TriPlayer::getSongID(songID);

        if (songID >= 0 && this->database != nullptr) {
            if (songID != this->currentSongID) {
                Metadata meta;
                meta.id = -3;
                if (this->database->openReadOnly()) {
                    meta = this->database->getMetadataForID(songID);
                    this->database->close();
                }
                this->currentSongID = songID;
                this->currentPath.clear();

                if (meta.id < 0) {
                    this->player->setTitle((meta.id == -2 ? "An error occurred" : "Nothing playing!"));
                    this->player->setArtist((meta.id == -2 ? "Please restart the overlay" : "Play a song"));
                    this->player->setDuration(0);
                } else {
                    this->player->setTitle(meta.title);
                    this->player->setArtist(meta.artist);
                    this->player->setDuration(meta.duration);
                }

                std::vector<uint8_t> buffer;
                if (!meta.imagePath.empty() && !Utils::Fs::readFile(meta.imagePath, buffer)) {
                    buffer.clear();
                }
                this->player->setAlbumArt(buffer);
            }

            TriPlayer::Status status;
            if (TriPlayer::getStatus(status)) {
                this->player->setPlaying(status == TriPlayer::Status::Playing);
            }
            double pos = 0.0;
            if (TriPlayer::getPosition(pos)) {
                this->player->setPosition(pos);
            }
            TriPlayer::Repeat repeat;
            if (TriPlayer::getRepeatMode(repeat)) {
                this->player->setRepeat(repeat != TriPlayer::Repeat::Off, repeat == TriPlayer::Repeat::One);
            }
            TriPlayer::Shuffle shuffle;
            if (TriPlayer::getShuffleMode(shuffle)) {
                this->player->setShuffle(shuffle == TriPlayer::Shuffle::On);
            }
            return;
        }

        // Direct path mode (Orpheus handoff or /music auto-scan without SQLite DB)
        TriPlayer::PathMeta pmeta;
        if (!TriPlayer::getPathMeta(pmeta)) {
            return;
        }

        this->curPosSec = pmeta.pos_sec;
        this->curDurSec = pmeta.dur_sec;
        this->curVol    = static_cast<double>(pmeta.volume);

        std::string pstr(pmeta.path);
        if (pstr != this->currentPath || this->currentSongID != -1) {
            this->currentSongID = -1;
            this->currentPath = pstr;
            if (pmeta.title[0]) {
                this->player->setTitle(pmeta.title);
                this->player->setArtist(pmeta.artist[0] ? pmeta.artist : "Orpheus · Background");
            } else {
                this->player->setTitle("Nothing playing!");
                this->player->setArtist(pmeta.queue_count > 0 ? "Press A on Play" : "No audio found");
            }
            std::vector<uint8_t> emptyArt;
            this->player->setAlbumArt(emptyArt);
        }

        this->player->setPlaying(pmeta.status == 0u);
        this->player->setTimeSeconds(
            static_cast<unsigned int>(pmeta.pos_sec + 0.5),
            static_cast<unsigned int>(pmeta.dur_sec + 0.5)
        );
        this->player->setRepeat(pmeta.repeat != 0u, pmeta.repeat == 1u);
        this->player->setShuffle(pmeta.shuffle != 0u);
    }

    bool Player::handleInput(u64 keysDown, u64, const HidTouchState &, HidAnalogStickState, HidAnalogStickState) {
        // Fix #48: Music Seeker (L -10s / R +10s) and quick ZL/ZR Volume
        if (keysDown & HidNpadButton_L) {
            double target = this->curPosSec - 10.0;
            if (target < 0.0) target = 0.0;
            TriPlayer::seekSeconds(target);
            this->ticks = 100;
            return true;
        }
        if (keysDown & HidNpadButton_R) {
            double target = this->curPosSec + 10.0;
            if (this->curDurSec > 1.0 && target > this->curDurSec - 0.5) target = this->curDurSec - 0.5;
            TriPlayer::seekSeconds(target);
            this->ticks = 100;
            return true;
        }
        if (keysDown & HidNpadButton_ZL) {
            double nv = this->curVol - 5.0;
            if (nv < 0.0) nv = 0.0;
            TriPlayer::setVolume(nv);
            this->curVol = nv;
            return true;
        }
        if (keysDown & HidNpadButton_ZR) {
            double nv = this->curVol + 5.0;
            if (nv > 100.0) nv = 100.0;
            TriPlayer::setVolume(nv);
            this->curVol = nv;
            return true;
        }
        return false;
    }
};
