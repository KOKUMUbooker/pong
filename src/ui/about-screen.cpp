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
            .x = Constants::screenHeight * 0.15f,
            .y = Constants::screenWidth * 0.1f,
            .width = Constants::screenWidth * 0.75f,
            .height = Constants::screenHeight * 0.75f
        };
    } 

    void AboutScreen::Draw(Screens& currentScreen)
    {
        this->DrawBackNav(currentScreen, Screens::Home);
        
        GuiGroupBox(this->sectionBounds, "ABOUT");
    }
}