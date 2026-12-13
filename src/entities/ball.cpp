#include "ball.hpp"
#include "constants.hpp"
#include "player.hpp"
#include "raylib.h"
#include "raymath.h"
//#include "utils.hpp"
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
        this->ballVelocity = Constants::defaultVectorVelocity;
        this->pos = Constants::defaultBallPos;
    }

    void Ball::SetVelocity(Vector2 velocity)
    {
        this->ballVelocity = velocity;
    }

    Vector2 Ball::GetVelocity()
    {
        return this->ballVelocity;
    }

    Vector2 Ball::GetNextPosition(Vector2& ballPos)
    {
        float deltaTime = GetFrameTime();
        // position = curPos * velocity * delta_time
        ballPos = Vector2Add(ballPos, Vector2Scale(this->ballVelocity, deltaTime));

        ballPos.x = Clamp(
            ballPos.x,
            0.0f,
            Constants::screenWidth - ballRadius
        );

        ballPos.y = Clamp(
            ballPos.y,
            0.0f,
            Constants::screenHeight - ballRadius
        );

        return ballPos;
    }

    Vector2 Ball::GetBallVelocityOnPlayerHit(Player player, bool isMainPlayer)
    {
        HitPointData hitData = player.GetPlayerHitPoint(this->pos, player.GetPlayerCenterY());
        // Utils::PrintPlayerHitpoint(hitData.hitpoint);
        float angle = hitData.Offset * Constants::maxBounceAngle;

        float radians = angle * DEG2RAD;
        float speed = Constants::ballSpeed;

        Vector2 velocity {};
        if (isMainPlayer)
        {
            velocity = {
                -speed * cosf(radians),
                speed * sinf(radians)
            };
        }
        else 
        {
            velocity = {
                speed * cosf(radians),
                speed * sinf(radians)
            };
        }

        return velocity;
    }

    Vector2 Ball::HandleCollision(Vector2& ballPos, Player& player1, Player& player2)
    {
        bool hitPlayer1 = CheckCollisionCircleRec(ballPos, this->ballRadius, player1.GetBounds());        
        bool hitPlayer2 = CheckCollisionCircleRec(ballPos, this->ballRadius, player2.GetBounds());

        if (hitPlayer2)
        {
            Vector2 velocity {GetBallVelocityOnPlayerHit(player2, player2.GetIsMainPlayer())};
            this->SetVelocity(velocity);
        }
        else if (hitPlayer1)
        {
            Vector2 velocity {GetBallVelocityOnPlayerHit(player1, player1.GetIsMainPlayer())};
            this->SetVelocity(velocity);
        }
        else if (ballPos.y == 0) // Top wall collision
        {
            Vector2 velocity { this->GetVelocity() };
            if (velocity.y < 0)
                velocity.y = velocity.y * -1;
            this->SetVelocity(velocity);
        }
        else if (ballPos.y == (Constants::screenHeight - ballRadius))  // Bottom wall collision
        {
            Vector2 velocity { this->GetVelocity() };
            if (velocity.y > 0)
                velocity.y = velocity.y * -1;
            this->SetVelocity(velocity);
        }

        return ballPos;
    }

    void Ball::HandleMotion(Player& player1, Player& player2)
    {
        Vector2 pos {this->GetPos()};
        
        pos = GetNextPosition(pos);
        pos = HandleCollision(pos, player1, player2);

        // Win condition
        if ( !(pos.x > player2.GetBallHitPointOnXAxis() && pos.x < player1.GetBallHitPointOnXAxis()) )
        {
            std::cout << "GAME OVER\n";
        }

        this->SetPos(pos);
    }

    void Ball::Draw()
    {
        DrawCircleV(this->GetPos(), this->ballRadius, MAROON);
    }
}
