#include "home.hpp"
#include "constants.hpp"
#include "raygui.h"
#include "raylib.h"
#include "constants.hpp"
#include "screens.hpp"

namespace UI 
{
    HomeScreen::HomeScreen()
    {
        this->sectionBounds = Rectangle {
            .x = Constants::screenHeight * 0.15f,
            .y = Constants::screenWidth * 0.1f,
            .width = Constants::screenWidth * 0.75f,
            .height = Constants::screenHeight * 0.75f
       };
    }

    void HomeScreen::DrawSectionBounds()
    {
       GuiGroupBox(this->sectionBounds, "PONG"); 
    }
    
    void HomeScreen::DrawBtn(Screens& currentScreen, const char* btnTxt , float heightOffset)
    {
        Rectangle playGameBtn {
            this->sectionBounds.x + (Constants::screenWidth * 0.25f),
            this->sectionBounds.y + heightOffset,
            Constants::screenWidth * 0.25,
            Constants::UIBtnHeight
        };
        bool clicked = GuiButton(playGameBtn, btnTxt);
        if (clicked)
            currentScreen = Screens::GameScreen;
    }

    void HomeScreen::DrawPlayGameBtn(Screens& currentScreen)
    {
        Rectangle playGameBtn {
            this->sectionBounds.x + (Constants::screenWidth * 0.25f),
            this->sectionBounds.y + Constants::UIBtnHeight,
            Constants::screenWidth * 0.25,
            Constants::UIBtnHeight
        };
        bool clicked = GuiButton(playGameBtn, "Play Game");
        if (clicked)
            currentScreen = Screens::GameScreen;
    }

    void HomeScreen::Draw(Screens& currentScreen)
    {
        DrawSectionBounds();
        DrawBtn(currentScreen, "Play Game", Constants::UIBtnHeight);
        // DrawPlayGameBtn(currentScreen);
    }
}