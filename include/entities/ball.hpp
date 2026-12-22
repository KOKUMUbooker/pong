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
            float ballRadius { Constants::ballRadius };
            float ballSpeed { Constants::ballSpeed };
            Vector2 ballVelocity { Constants::ballSpeed, 0.0f }; // Initial velocity is on a straight line on x axis
            Vector2 GetNextPosition(Vector2& ballPos); 
            Vector2 HandleCollision(Vector2& ballPos, Player& player1, Player& player2, float gameSettingBallSpeed); 
            Vector2 GetBallVelocityOnPlayerHit(Player player1, bool isMainPlayer, float gameSettingBallSpeed);
            
        public:
            Ball();
            Ball(float Radius);
            void Draw();
            void Reset(float gameSettingBallSpeed);
            void HandleMotion(Player& player1, Player& player2, float gameSettingBallSpeed, bool gamePaused);
            void SetVelocity(Vector2 dir);
            Vector2 GetVelocity();
            float GetBallRadius();
            float GetBallSpeed();
            void setBallSpeed(float ballspeed);
    };
}