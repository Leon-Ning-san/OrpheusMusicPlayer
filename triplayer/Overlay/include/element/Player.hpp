#ifndef ELEMENT_PLAYER_HPP
#define ELEMENT_PLAYER_HPP

#include "tesla.hpp"
#include "Utils.hpp"

namespace Element {
    // Forward declaration
    class Button;

    // The Player element contains all the text, controls and other
    // elements contained in the overlay.
    class Player : public tsl::elm::Element {
        private:
            // Player elements
            Bitmap albumArt;        // Album art image
            Button * shuffle;       // Shuffle button
            Button * previous;      // Previous button
            Button * play;          // Play/pause button
            Button * next;          // Next button
            Button * repeat;        // Repeat button
            Button * stop;          // Stop sysmodule button

            // Song metadata
            bool defaultArt;        // albumArt contains default image
            std::string title;      // Song title
            std::string artist;     // Artist title
            std::string position;   // Position text
            std::string duration;   // Duration text

            // Cached values
            unsigned int durationSecs;
            unsigned int positionSecs;
            bool playing;
            bool repeatOn;
            bool repeatOne;
            bool shuffled;

        public:
            // Constructor sets up all elements
            Player();

            void setTitle(const std::string &);
            void setArtist(const std::string &);
            void setPosition(const double);
            void setDuration(const unsigned int);
            void setTimeSeconds(const unsigned int posSec, const unsigned int durSec);
            void setPlaying(const bool);
            void setRepeat(const bool, const bool);
            void setShuffle(const bool);
            void setAlbumArt(std::vector<uint8_t> &);

            tsl::elm::Element * requestFocus(tsl::elm::Element *, tsl::FocusDirection) override;
            void draw(tsl::gfx::Renderer *) override;
            void layout(u16, u16, u16, u16) override;
            bool onTouch(tsl::elm::TouchEvent event, s32 currX, s32 currY, s32 prevX, s32 prevY, s32 initialX, s32 initialY) override;

            // Delete all button elements
            ~Player();
    };
};

#endif