#pragma once
#include "entity.hpp"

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
            void HandleMovement();
            BallDirection direction { BallDirection::Right };

        public:
            Ball();
            Ball(float Radius);
            void Draw();
            void Reset();
            void SetDirection(BallDirection dir);
            BallDirection GetDirection();
    };
}