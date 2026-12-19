#include "settings-screen.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "screens.hpp"

namespace UI 
{
    SettingsScreen::SettingsScreen() : BaseScreen(true)
    {}

    void SettingsScreen::Draw(Screens& currentScreen)
    {
        this->DrawBackNav(currentScreen, Screens::Home);
        DrawText("Settings screen", Constants::screenWidth * 0.5, Constants::screenHeight * 0.5, 24, BLACK);
    }
}