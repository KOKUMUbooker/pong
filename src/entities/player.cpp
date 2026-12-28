#include "player.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "raymath.h"
#include "theme.hpp"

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

    void Player::Reset(bool isNewRound)
    {
        this->pos = GetDefaultPlayerPos();
        if (!isNewRound)
            this->score = 0;
    }

    bool Player::GetIsMainPlayer()
    {
        return this->isMainPlayer;
    }

    float Player::getPlayerHeight()
    {
        return this->playerHeight;
    }

    void Player::setPlayerHeight(float playerHeight)
    {
        this->playerHeight = playerHeight;
    }

    float Player::getPlayerSpeed()
    {
        return this->playerSpeed;
    }

    void Player::setPlayerSpeed(float playerSpeed)
    {
        this->playerSpeed = playerSpeed;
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
            DrawRectangleRounded(rec, 0.5f, 8, Theme::playerOneColor);
        }
        else 
        { 
            DrawRectangleRounded(rec, 0.5f, 8, Theme::playerTwoColor);
        }
    }

    void Player::HandleInput(float player1Speed, bool gamePaused)
    {
        if (gamePaused)
            return;

        if (!this->isMainPlayer)
            return;

        float deltaTime = GetFrameTime();
        Vector2 pos = this->GetPos();

        if (IsKeyDown(KEY_UP))
            pos.y -= player1Speed * deltaTime;

        if (IsKeyDown(KEY_DOWN))
            pos.y += player1Speed * deltaTime;

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::GameScreenHeight - this->playerHeight
        );

        this->SetPos(pos);
    }

    // NOTE: in raylib the lower you go the higher y-axis increases
    void Player::HandleAI(Vector2 ballPos, bool twoPlayerModeEnabled, float player2Speed, bool gamePaused)
    {
        if (gamePaused)
            return;

        if (this->isMainPlayer)
            return;

        if (twoPlayerModeEnabled)
        {
            this->Player2HandleInput();
            return;
        }

        float deltaTime = GetFrameTime();
        Vector2 pos = this->GetPos();

        float playerCenterY {this->GetPlayerCenterY()};
        float difference {playerCenterY - ballPos.y};
        float deadZone = 10.0f;

        // If ball is lower that player, the difference is negative hence comparison against -deadzone
        if (difference < -deadZone)
        {
            pos.y += player2Speed * deltaTime; // Move player down
        }
        else if (difference > deadZone)
        {
            pos.y -= player2Speed * deltaTime; // Move the player up
        }

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::GameScreenHeight - Constants::playerHeight
        );

        this->SetPos(pos);
    }

    void Player::Player2HandleInput() 
    {
        if (this->isMainPlayer)
            return;

        float deltaTime = GetFrameTime();
        Vector2 pos = this->GetPos();

        if (IsKeyDown(KEY_W))
            pos.y -= this->playerSpeed * deltaTime;

        if (IsKeyDown(KEY_S))
            pos.y += this->playerSpeed * deltaTime;

        pos.y = Clamp(
            pos.y,
            0.0f,
            Constants::GameScreenHeight - this->playerHeight
        );

        this->SetPos(pos);
    }
}