#include "about-screen.hpp"
#include "base-screen.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "screens.hpp"

namespace UI 
{
    AboutScreen::AboutScreen() : BaseScreen(true)
    {} 

    void AboutScreen::Draw(Screens& currentScreen)
    {
        this->DrawBackNav(currentScreen, Screens::Home);
        DrawText("About screen", Constants::screenWidth * 0.5, Constants::screenHeight * 0.5, 24, BLACK);
    }
}