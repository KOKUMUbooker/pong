#include "ball.hpp"
#include "constants.hpp"
#include "player.hpp"
#include "raylib.h"
#include "raymath.h"
#include "utils.hpp"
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

    Vector2 Ball::HandleCollision(Vector2& ballPos, Player& player1, Player& player2)
    {
       bool hitPlayer1 = CheckCollisionCircleRec(this->GetPos(), this->ballRadius, player1.GetBounds());
        // if (hitPlayer1) std::cout << TextFormat("++++++ Hit player 1 ++++++++ x = %.1f , y %.1f\n",player1.GetPos().x, player1.GetPos().y) ;
        
        bool hitPlayer2 = CheckCollisionCircleRec(this->GetPos(), this->ballRadius, player2.GetBounds());
       // if (hitPlayer2)  std::cout << TextFormat("++++++ Hit player 2 ++++++++ x = %.1f , y %.1f\n",player2.GetPos().x, player2.GetPos().y) ;

        // TODO: Will change later
        // For now we'll still move the ball across the x axis
        if (hitPlayer2)
        {
            Vector2 velocity {this->GetVelocity()};
            if (velocity.x < 0.0f) velocity.x = velocity.x * -1.0f;
            this->SetVelocity(velocity);
            // Utils::PrintPlayerHitpoint(player2.GetPlayerHitPoint(this->pos, player2.GetPlayerCenterY()));
        }
        else if (hitPlayer1)
        {
            Vector2 velocity {this->GetVelocity()};
            if (velocity.x > 0.0f) velocity.x = velocity.x * -1.0f;
            this->SetVelocity(velocity);
            HitPointData hitData = player1.GetPlayerHitPoint(this->pos, player1.GetPlayerCenterY());
            Utils::PrintPlayerHitpoint(hitData.hitpoint);
            std::cout << "hit offset : " << hitData.Offset << "\n";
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
