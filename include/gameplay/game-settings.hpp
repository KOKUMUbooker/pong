#pragma once
#include "player.hpp"

namespace Gameplay 
{
    class Settings
    {
        private:
            bool twoPlayerModeEnabled;
            float ballSpeed;
            float player1Speed;
            float player2Speed;

        public:
            Settings();
            bool get2PlayerModeEnabled();
            void setPlayerModeEnabled(bool enabled);
            float getBallSpeed();
            void setBallSpeed(float speed);
            float getPlayerSpeed(Entities::WhichPlayer player);
            void setPlayeSpeed(Entities::WhichPlayer player, float speed);
    };
}