#include "utils.hpp"
#include "player.hpp"
#include <iostream>
#include "constants.hpp"

namespace Utils 
{
    void PrintPlayerHitpoint(Entities::PlayerHitPoint hitPoint)
    {
        if (hitPoint == Entities::PlayerHitPoint::Top)
            std::cout << "Hit Top \n";
        else if (hitPoint == Entities::PlayerHitPoint::Bottom)  
            std::cout << "Hit Bottom \n";
        else 
            std::cout << "Hit Center \n";
    }

    bool CheckGameOver(float ballXPos, float ballRadius)
    {
        bool gameOver {false};
        // if ( !(pos.x > player2.GetBallHitPointOnXAxis() && pos.x < player1.GetBallHitPointOnXAxis()) )
        if (ballXPos == 0 || ballXPos == (Constants::screenWidth - ballRadius))
        {
            gameOver = true;
            std::cout << "GAME OVER\n";
        }

        return gameOver;
    }
}