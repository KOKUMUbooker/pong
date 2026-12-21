#pragma once
#include "constants.hpp"
#include "player.hpp"

namespace Gameplay 
{
    class Settings
    {
        private:
            bool twoPlayerModeEnabled {false};
            float ballSpeed {Constants::ballSpeed};
            float player1Speed {Constants::playerSpeed};
            float player2Speed {Constants::playerSpeed};

        public:
            Settings();
            bool get2PlayerModeEnabled();
            void set2PlayerModeEnabled(bool enabled);
            float getBallSpeed();
            void setBallSpeed(float speed);
            float getPlayerSpeed(Entities::WhichPlayer player);
            void setPlayerSpeed(Entities::WhichPlayer player, float speed);
            void ResetSettings();
    };
}