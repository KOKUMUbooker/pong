#include "utils.hpp"
#include "player.hpp"
#include <iostream>
#include "raygui.h"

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
}