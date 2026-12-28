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
            .x = Constants::screenWidth * 0.125f,
            .y = Constants::screenHeight * 0.15f,
            .width = Constants::screenWidth * 0.75f,
            .height = Constants::screenHeight * 0.7f
        };
    }

    void HomeScreen::DrawDecorations()
    {
        Vector2 topLeftEdge { 25,25 };
        const Color paleGray  { 155, 155, 155, 255 }; // was 130 at alpha 200
        const Color fadedGray { 191, 191, 191, 255 }; // was 130 at alpha 120
        // DrawCircleV(topLeftEdge, Constants::ballRadius, GRAY);
        DrawCircleGradient(topLeftEdge, Constants::ballRadius, paleGray ,GRAY);
        DrawCircleLinesEx({topLeftEdge.x + Constants::ballRadius * 3, topLeftEdge.y }, Constants::ballRadius, 4.0f , paleGray);
        DrawCircleLinesEx({topLeftEdge.x, topLeftEdge.y + Constants::ballRadius* 3}, Constants::ballRadius, 4.0f , paleGray);

        Vector2 bottomRightEdge { Constants::screenWidth - 25, Constants::screenHeight - 25 };
        // DrawCircleV(bottomRightEdge, Constants::ballRadius, GRAY);
        DrawCircleGradient(bottomRightEdge, Constants::ballRadius, paleGray, GRAY);
        DrawCircleLinesEx({bottomRightEdge.x - Constants::ballRadius * 3, bottomRightEdge.y }, Constants::ballRadius, 4.0f , paleGray);
        DrawCircleLinesEx({bottomRightEdge.x, bottomRightEdge.y - Constants::ballRadius* 3}, Constants::ballRadius, 4.0f , paleGray);

        Vector2 bottomLeftEdge { 25, Constants::screenHeight - 25};
        DrawTriangleGradient(
            { bottomLeftEdge.x, bottomLeftEdge.y - Constants::ballRadius * 4 },
            bottomLeftEdge, 
            { bottomLeftEdge.x + Constants::ballRadius * 4, bottomLeftEdge.y },
            paleGray, GRAY, fadedGray);

        Vector2 topRightEdge { Constants::screenWidth - 25, 25 };
        DrawTriangleGradient(
            topRightEdge,
            { topRightEdge.x - Constants::ballRadius * 4, topRightEdge.y}, 
            { topRightEdge.x ,topRightEdge.y + Constants::ballRadius * 4  },
            paleGray, GRAY, fadedGray);
    }

    void HomeScreen::DrawSectionBounds()
    {
       GuiGroupBox(this->sectionBounds, "PONG"); 
    }
    
    void HomeScreen::DrawNavBtn(Screens& currentScreen, Screens targetScreen, const char* btnTxt , float heightOffset)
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
        DrawDecorations();
        DrawSectionBounds();
        DrawNavBtn(currentScreen, Screens::Game , GuiIconText(ICON_PLAYER_PLAY, "Play Game") , Constants::UIBtnHeight);
        DrawNavBtn(currentScreen,  Screens::Settings , GuiIconText(ICON_GEAR, "Settings"), Constants::UIBtnHeight * 2 + (Constants::UIBtnHeight/2));
        DrawNavBtn(currentScreen,  Screens::Help , GuiIconText(ICON_HELP, "Help"), Constants::UIBtnHeight * 4);
        DrawNavBtn(currentScreen,  Screens::About , GuiIconText(ICON_TEXT_POPUP, "About"), Constants::UIBtnHeight * 5 + (Constants::UIBtnHeight/2));
        
        #ifndef __EMSCRIPTEN__ // Hide this button in web
        // Quit game btn
        bool quitClicked = GuiButton(
            Rectangle {
                this->sectionBounds.x + (Constants::screenWidth * 0.25f),
                this->sectionBounds.y + (Constants::UIBtnHeight * 7),
                Constants::screenWidth * 0.25,
                Constants::UIBtnHeight
            }, 
            GuiIconText(ICON_EXIT, "Quit Game"));
        if (quitClicked)
            CloseWindow();
            #endif
    }
}