#include "base-screen.hpp"
#include "raygui.h"
#include "raylib.h"
#include "constants.hpp"
#include "screens.hpp"

namespace UI 
{
    BaseScreen::BaseScreen()
    {}

    BaseScreen::BaseScreen(bool shouldHaveBackNav) : hasBackNav {shouldHaveBackNav}
    {} 

    void BaseScreen::DrawBackNav(Screens& currentScreen, Screens targetScreen)
    {
        bool clicked = GuiButton(
     Rectangle {
                Constants::screenWidth * 0.0125, 
                Constants::screenHeight * 0.0125, 
                Constants::UIBtnWidth + 24 , 
                Constants::UIBtnHeight
            }, 
            GuiIconText(ICON_ARROW_LEFT, "Back"));
        
        // When clicked:
        if (clicked) {
            currentScreen = targetScreen;
        }
    }
}