#include "player.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "raymath.h"

namespace Entities 
{
    Vector2 Player::GetDefaultPlayerPos()
    {
        Vector2 pos {};
        pos.y = Constants::screenHeight / 3.0f;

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

    float Player::GetBallHitPointOnXAxis()
    {
        float point { Constants::playerEdgeOffset + Constants::playerWidth };
        if (this->isMainPlayer)
        {
            point = Constants::screenWidth - (Constants::playerEdgeOffset + Constants::playerWidth);
        }

        return point;
    }

    void Player::Draw()
    {
        Vector2 pos {this->GetPos()};
        if (isMainPlayer) 
        { 
            DrawRectangle(pos.x, pos.y, Constants::playerWidth, Constants::playerHeight, DARKGREEN);
        }
        else 
        { 
            DrawRectangle(pos.x, pos.y, Constants::playerWidth, Constants::playerHeight, BLACK);
        }
    }

    void Player::HandleInput()
    {
        if (!this->isMainPlayer)
            return;

        float deltaTime = GetFrameTime();
        Vector2 pos = this->GetPos();

        const float playerHeight = Constants::screenHeight / 3.0f;

        if (IsKeyDown(KEY_UP))
            pos.y -= Constants::playerSpeed * deltaTime;

        if (IsKeyDown(KEY_DOWN))
            pos.y += Constants::playerSpeed * deltaTime;

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::screenHeight - playerHeight
        );

        this->SetPos(pos);
    }
}