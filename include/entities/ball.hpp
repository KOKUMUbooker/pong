#pragma once
#include "entity.hpp"
#include "player.hpp"

namespace Entities 
{
    enum BallDirection
    {
        Left = 1,
        Right = 2
    };

    class Ball : public Entity
    {
        private:
            float ballRadius;
            BallDirection direction { BallDirection::Right };
            
        public:
            Ball();
            Ball(float Radius);
            void Draw();
            void Reset();
            void HandleBallMovement(Player& player1, Player& player2);
            void SetDirection(BallDirection dir);
            BallDirection GetDirection();
    };
}