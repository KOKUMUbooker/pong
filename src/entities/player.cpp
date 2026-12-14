#include "player.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "raymath.h"

namespace Entities 
{
    Vector2 Player::GetDefaultPlayerPos()
    {
        Vector2 pos {};
        pos.y = Constants::playerYStartPoint;

        if (this->isMainPlayer)
        {
            pos.x = Constants::screenWidth - (Constants::playerWidth + Constants::playerEdgeOffset);
        }
        else 
        {
            pos.x = Constants::playerEdgeOffset;
        }

        return pos;
    }

    Player::Player (bool isMainPlayer)
    {
        this->isMainPlayer = isMainPlayer;
        this->pos = GetDefaultPlayerPos();
    }

    float Player::GetPlayerCenterY()
    {
        return this->pos.y + (Constants::playerHeight/2.0f);
    } 

    Rectangle Player::GetBounds()
    {
         Vector2 pos = GetPos();

        return {
            pos.x,
            pos.y,
            Constants::playerWidth,
            Constants::playerHeight
        };
    }

    void Player::Reset()
    {
        this->pos = GetDefaultPlayerPos();
    }

    bool Player::GetIsMainPlayer()
    {
        return this->isMainPlayer;
    }

    float Player::GetBallHitPointOnXAxis()
    {
        float point { Constants::playerEdgeOffset + Constants::playerWidth };
        if (this->isMainPlayer)
        {
            point = Constants::screenWidth - (Constants::playerEdgeOffset + Constants::playerWidth);
        }

        return point;
    }

    // collisionOffset = (BallY - PlayerCenter) / (PlayerHeight / 2)
    HitPointData Player::GetPlayerHitPoint(Vector2& ballPos, float playerCenter)
    {
        float collisionOffset = (ballPos.y - playerCenter) / (Constants::playerHeight / 2);
        PlayerHitPoint hitPoint {PlayerHitPoint::Center};
        if (collisionOffset < 0) 
            hitPoint = PlayerHitPoint::Top;
        else if (collisionOffset > 0)
            hitPoint = PlayerHitPoint::Bottom;

        return {collisionOffset, hitPoint};
    }

    void Player::Draw()
    {
        Vector2 pos {this->GetPos()};
        Rectangle rec {pos.x, pos.y, Constants::playerWidth, Constants::playerHeight};
        if (isMainPlayer) 
        { 
           // std::cout << TextFormat("###### player 1  x = %.1f , y %.1f, mid : %.1f  ######\n",this->pos.x, this->pos.y, GetPlayerCenterY());
            DrawRectangleRounded(rec, 0.5f, 8, DARKGREEN);
        }
        else 
        { 
            DrawRectangleRounded(rec, 0.5f, 8, BLACK);
        }
    }

    void Player::HandleInput()
    {
        if (!this->isMainPlayer)
            return;

        float deltaTime = GetFrameTime();
        Vector2 pos = this->GetPos();

        if (IsKeyDown(KEY_UP))
            pos.y -= Constants::playerSpeed * deltaTime;

        if (IsKeyDown(KEY_DOWN))
            pos.y += Constants::playerSpeed * deltaTime;

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::screenHeight - Constants::playerHeight
        );

        this->SetPos(pos);
    }

    void Player::HandleAI(Vector2 ballPos)
    {
        if (this->isMainPlayer)
            return;

        float deltaTime = GetFrameTime();
        Vector2 pos = this->GetPos();

        float playerCenterY {this->GetPlayerCenterY()};
        float deadZone = 10.0f;

        if (ballPos.y > playerCenterY)
        {
            pos.y += Constants::playerSpeed * deltaTime;
            // std::cout << "Ball lower than player\n";
        }
        else if (ballPos.y < playerCenterY)
        {
            pos.y -= Constants::playerSpeed * deltaTime;
            // std::cout << "Ball higher than player\n";
        }

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::screenHeight - Constants::playerHeight
        );

        this->SetPos(pos);
    }

    // TODO: Remember TO REMOVE THIS
    void Player::TempPlayer2HandleInput() 
    {
        if (this->isMainPlayer)
            return;

        float deltaTime = GetFrameTime();
        Vector2 pos = this->GetPos();

        const float playerHeight = Constants::screenHeight / 3.0f;

        if (IsKeyDown(KEY_W))
            pos.y -= Constants::playerSpeed * deltaTime;

        if (IsKeyDown(KEY_S))
            pos.y += Constants::playerSpeed * deltaTime;

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::screenHeight - playerHeight
        );

        this->SetPos(pos);
    }
}