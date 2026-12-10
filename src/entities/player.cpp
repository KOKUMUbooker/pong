#include "player.hpp"
#include "constants.hpp"
#include "raylib.h"

namespace Entities 
{
    Player::Player (bool isMainPlayer)
    {
        this->isMainPlayer = isMainPlayer;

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

        this->pos = pos;
    }

    void Player::Draw()
    {
        Vector2 pos {this->GetPos()};
        if (isMainPlayer) 
        { 
            DrawRectangle(pos.x, pos.y, Constants::playerWidth, Constants::screenHeight / 3, DARKGREEN);
        }
        else 
        { 
            DrawRectangle(pos.x, pos.y, Constants::playerWidth, Constants::screenHeight / 3, BLACK);
        }
    }
}