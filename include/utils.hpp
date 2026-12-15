#include "player.hpp"
#pragma once

namespace Utils 
{
    void PrintPlayerHitpoint(Entities::PlayerHitPoint hitPoint);
    bool CheckGameOver(float ballXPos, float ballRadius);
    void DrawGameScreenDivider();
}