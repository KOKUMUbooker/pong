#include "ball.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "raymath.h"
#include <iostream>

namespace Entities 
{
    Ball::Ball() : ballRadius {Constants::ballRadius}
    {
        this->pos = Constants::defaultBallPos;
    }

    Ball::Ball(float radius)
    {
        this->ballRadius = radius;
    }

    void Ball::Reset()
    {
        this->direction = BallDirection::Right;
        this->pos = Constants::defaultBallPos;
    }

    void Ball::SetDirection(BallDirection direction)
    {
        this->direction = direction;
    }

    BallDirection Ball::GetDirection()
    {
        return this->direction;
    }

    void Ball::HandleBallMovement(Player& player1, Player& player2)
    {
        float deltaTime = GetFrameTime();
        Vector2 pos {this->GetPos()};
        
        if (this->direction == BallDirection::Right)
        {
            pos.x += Constants::ballSpeed * deltaTime;
        }
        else 
        {
            pos.x -= Constants::ballSpeed * deltaTime;
        }

        pos.x = Clamp(
            pos.x,
            0.0f,
            Constants::screenWidth - ballRadius
        );

        if (pos.x == 0)
        {
            this->SetDirection(BallDirection::Right);
        }
        else if (pos.x == (Constants::screenWidth - Constants::ballRadius))
        {
            this->SetDirection(BallDirection::Left);
        }

        bool hitPlayer1 = CheckCollisionCircleRec(GetPos(), this->ballRadius, player1.GetBounds());
        if (hitPlayer1) std::cout << "++++++ Hit player 1 ++++++++\n" ;
        
        bool hitPlayer2 = CheckCollisionCircleRec(GetPos(), this->ballRadius, player2.GetBounds());
        if (hitPlayer2) std::cout << "------ Hit player 2 -------\n" ;

        // Rectangle rec;
        // bool CheckCollisionCircleRec(Vector2 center, float radius, Rectangle rec); // Check collision between circle and rectangle
        this->SetPos(pos);
    }

    void Ball::Draw()
    {
        DrawCircleV(this->GetPos(), this->ballRadius, MAROON);
    }
}
