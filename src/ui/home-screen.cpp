#include "home-screen.hpp"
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
    
    void HomeScreen::DrawBtn(Screens& currentScreen, Screens targetScreen, const char* btnTxt , float heightOffset)
    {
        Rectangle playGameBtn {
            this->sectionBounds.x + (Constants::screenWidth * 0.25f),
            this->sectionBounds.y + heightOffset,
            Constants::screenWidth * 0.25,
            Constants::UIBtnHeight
        };
        bool clicked = GuiButton(playGameBtn, btnTxt);
        if (clicked)
            currentScreen = targetScreen;
    }

    void HomeScreen::Draw(Screens& currentScreen)
    {
        DrawSectionBounds();
        DrawBtn(currentScreen, Screens::GameScreen ,"Play Game", Constants::UIBtnHeight);
        DrawBtn(currentScreen,  Screens::Settings ,"Settings", Constants::UIBtnHeight * 2 + (Constants::UIBtnHeight/2));
        DrawBtn(currentScreen,  Screens::Help ,"Help", Constants::UIBtnHeight * 4);
        DrawBtn(currentScreen,  Screens::About ,"About", Constants::UIBtnHeight * 5 + (Constants::UIBtnHeight/2));
    }
}