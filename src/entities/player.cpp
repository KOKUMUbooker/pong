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
            pos.x = Constants::GameScreenWidth - (Constants::playerWidth + Constants::playerEdgeOffset);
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

    int Player::GetScore()
    {
        return this->score;
    }

    void Player::IncrementScore()
    {
        ++this->score;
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
        this->score = 0;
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
            point = Constants::GameScreenWidth - (Constants::playerEdgeOffset + Constants::playerWidth);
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
            Constants::GameScreenHeight - Constants::playerHeight
        );

        this->SetPos(pos);
    }

    // NOTE: in raylib the lower you go the higher y-axis increases
    void Player::HandleAI(Vector2 ballPos)
    {
        if (this->isMainPlayer)
            return;

        float deltaTime = GetFrameTime();
        Vector2 pos = this->GetPos();

        float playerCenterY {this->GetPlayerCenterY()};
        float difference {playerCenterY - ballPos.y};
        float deadZone = 10.0f;

        // If ball is lower that player, the difference is negative hence comparison against -deadzone
        if (difference < -deadZone)
        {
            pos.y += Constants::playerSpeed * deltaTime; // Move player down
        }
        else if (difference > deadZone)
        {
            pos.y -= Constants::playerSpeed * deltaTime; // Move the player up
        }

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::GameScreenHeight - Constants::playerHeight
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

        const float playerHeight = Constants::GameScreenHeight / 3.0f;

        if (IsKeyDown(KEY_W))
            pos.y -= Constants::playerSpeed * deltaTime;

        if (IsKeyDown(KEY_S))
            pos.y += Constants::playerSpeed * deltaTime;

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::GameScreenHeight - playerHeight
        );

        this->SetPos(pos);
    }
}