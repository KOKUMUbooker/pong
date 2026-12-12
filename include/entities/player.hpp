#pragma once
#include "entity.hpp"
#include "raylib.h"

namespace Entities 
{
    class Player: public Entity
    {
        private:
            bool isMainPlayer {false};
            Vector2 GetDefaultPlayerPos();

        public:
            Player();
            Player(bool isMainPlayer);
            void Draw();
            void Reset();
            void HandleInput();
            void TempPlayer2HandleInput();
            Rectangle GetBounds();
            float GetPaddleCenterY();
            // Gets the player's stating point of contact with the ball on x axis
            // Is useful for calculating the area for where when the ball is present the game isn't over
            float GetBallHitPointOnXAxis();
    };
}