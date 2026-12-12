#pragma once
#include "constants.hpp"
#include "entity.hpp"
#include "player.hpp"
#include "raylib.h"

namespace Entities 
{
    class Ball : public Entity
    {
        private:
            float ballRadius;
            Vector2 ballVelocity {Constants::defaultVectorVelocity}; // Initial velocity is on a straight line
            
        public:
            Ball();
            Ball(float Radius);
            void Draw();
            void Reset();
            void HandleBallMovement(Player& player1, Player& player2);
            void SetVelocity(Vector2 dir);
            Vector2 GetVelocity();
    };
}