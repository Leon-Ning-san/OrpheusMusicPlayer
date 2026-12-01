#include "Database.hpp"
#include "ipc/TriPlayer.hpp"
#include "gui/Error.hpp"
#include "gui/Player.hpp"
#include "TriOverlay.hpp"

TriOverlay::TriOverlay() : tsl::Overlay() {
    this->database = nullptr;
    this->dbInitialized = false;
    this->triInitialized = false;
}

void TriOverlay::initServices() {
    fsdevMountSdmc();
    this->triInitialized = TriPlayer::initialize();

    this->database = new Database();
    this->dbInitialized = this->database->openReadOnly();
    this->database->close();
}

void TriOverlay::exitServices() {
    delete this->database;
    this->database = nullptr;

    if (this->triInitialized) {
        TriPlayer::exit();
        this->triInitialized = false;
    }

    fsdevUnmountDevice("sdmc");
}

std::unique_ptr<tsl::Gui> TriOverlay::loadInitialGui() {
    // Only fail if sys-triplayer IPC service itself is not running;
    // DB is optional when playing direct paths from Orpheus or auto-scan.
    if (!this->triInitialized) {
        return std::make_unique<Gui::Error>();
    }
    return std::make_unique<Gui::Player>(this->dbInitialized ? this->database : nullptr);
}
