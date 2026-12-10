#include "ball.hpp"
#include "constants.hpp"

namespace Entities 
{
    Ball::Ball() : ballRadius {Constants::ballRadius}
    {
        Vector2 defaultPosition = {
            Constants::screenWidth / 2.0f,
            Constants::screenHeight / 2.0f
        };
        this->pos = defaultPosition;
    }

    Ball::Ball(float radius)
    {
        this->ballRadius = radius;
    }

    void Ball::Draw()
    {
        DrawCircleV(this->GetPos(), this->ballRadius, MAROON);
    }
}
