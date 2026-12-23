#include "about-screen.hpp"
#include "base-screen.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "screens.hpp"
#include "raygui.h"

namespace UI 
{
    AboutScreen::AboutScreen() : BaseScreen(true)
    {
        this->sectionBounds = Rectangle {
            .x = Constants::screenWidth * 0.125f,
            .y = Constants::screenHeight * 0.15f,
            .width = Constants::screenWidth * 0.75f,
            .height = Constants::screenHeight * 0.7f
        };
    } 

    void AboutScreen::Draw(Screens& currentScreen)
    {
        this->DrawBackNav(currentScreen, Screens::Home);

        GuiGroupBox(this->sectionBounds, "ABOUT");
    }
}