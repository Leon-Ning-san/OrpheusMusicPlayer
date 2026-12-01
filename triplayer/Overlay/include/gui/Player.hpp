#ifndef GUI_PLAYER_HPP
#define GUI_PLAYER_HPP

#include <string>
#include "tesla.hpp"

class Database;
namespace Element {
    class Player;
};

namespace Gui {
    class Player : public tsl::Gui {
        private:
            Database * database;
            Element::Player * player;
            unsigned char ticks;

            int currentSongID;
            std::string currentPath;
            double curPosSec;
            double curDurSec;
            double curVol;

        public:
            explicit Player(Database *);

            tsl::elm::Element * createUI() override;
            void update() override;
            bool handleInput(u64 keysDown, u64 keysHeld, const HidTouchState & touchPos,
                             HidAnalogStickState joyStickPosLeft, HidAnalogStickState joyStickPosRight) override;
    };
};

#endif
