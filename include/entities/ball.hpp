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
            Vector2 GetNextPosition(Vector2& ballPos); 
            Vector2 HandleCollision(Vector2& ballPos, Player& player1, Player& player2); 
            Vector2 GetBallVelocityOnPlayerHit(Player player1, bool isMainPlayer);
            
        public:
            Ball();
            Ball(float Radius);
            void Draw();
            void Reset();
            void HandleMotion(Player& player1, Player& player2);
            void SetVelocity(Vector2 dir);
            Vector2 GetVelocity();
            float GetBallRadius();
    };
}