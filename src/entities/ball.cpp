#include "ball.hpp"
#include "constants.hpp"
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

    void Ball::HandleBallMovement(Player& player1, Player& player2)
    {
        float deltaTime = GetFrameTime();
        Vector2 pos {this->GetPos()};
        
        // position = curPos * velocity * deltat_time
        pos = Vector2Add(this->pos, Vector2Scale(this->ballVelocity, deltaTime));

        pos.x = Clamp(
            pos.x,
            0.0f,
            Constants::screenWidth - ballRadius
        );

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::screenHeight - ballRadius
        );

        //======================= Collision checks  =================================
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
            Utils::PrintPlayerHitpoint(player1.GetPlayerHitPoint(this->pos, player1.GetPlayerCenterY()));
        }
        else if ( !(pos.x > player2.GetBallHitPointOnXAxis() && pos.x < player1.GetBallHitPointOnXAxis()) )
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
