#include "help-screen.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "screens.hpp"

namespace UI 
{
    HelpScreen::HelpScreen() : BaseScreen(true)
    {}

    void HelpScreen::Draw(Screens& currentScreen)
    {
        this->DrawBackNav(currentScreen, Screens::Home);
        DrawText("Help screen", Constants::screenWidth * 0.5, Constants::screenHeight * 0.5, 24, BLACK);
    }
}