#pragma once
#include "entity.hpp"
#include "raylib.h"

namespace Entities 
{
    enum PlayerHitPoint
    {
        Top = -1,
        Center = 0,
        Bottom = 1
    };

    enum WhichPlayer
    {
        One = 1,
        Two = 2
    };

    struct HitPointData
    {
        float Offset {0.0f};
        PlayerHitPoint hitpoint;
    };

    class Player: public Entity
    {
        private:
            bool isMainPlayer {false};
            Vector2 GetDefaultPlayerPos();
            int score {0};
            
        public:
            Player();
            Player(bool isMainPlayer);
            void Draw();
            void Reset();
            void HandleInput();
            void HandleAI(Vector2 ballPos);
            void TempPlayer2HandleInput();
            Rectangle GetBounds();
            float GetPlayerCenterY();
            HitPointData GetPlayerHitPoint(Vector2& ballPos, float playerCenterY);
            // Gets the player's stating point of contact with the ball on x axis
            // Is useful for calculating the area for where when the ball is present the game isn't over
            float GetBallHitPointOnXAxis();
            bool GetIsMainPlayer();
            int GetScore();
            void IncrementScore();
    };
}