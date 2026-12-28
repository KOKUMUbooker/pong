#include "home-screen.hpp"
#include "constants.hpp"
#include "raygui.h"
#include "raylib.h"
#include "constants.hpp"
#include "screens.hpp"
#include "theme.hpp"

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
        const float r { Constants::ballRadius };
        const float thickness { 4.0f };

        // Top left: Player Two orange
        Vector2 topLeftEdge { 25, 25 };
        DrawCircleGradient(topLeftEdge, r, Theme::textColor, Theme::playerTwoColor);
        DrawCircleLinesEx({ topLeftEdge.x + r * 3, topLeftEdge.y }, r, thickness, Theme::playerTwoColor);
        DrawCircleLinesEx({ topLeftEdge.x, topLeftEdge.y + r * 3 }, r, thickness, Theme::playerTwoColor);

        // Bottom right: Player One green
        Vector2 bottomRightEdge { Constants::screenWidth - 25, Constants::screenHeight - 25 };
        DrawCircleGradient(bottomRightEdge, r, Theme::textColor, Theme::playerOneColor);
        DrawCircleLinesEx({ bottomRightEdge.x - r * 3, bottomRightEdge.y }, r, thickness, Theme::playerOneColor);
        DrawCircleLinesEx({ bottomRightEdge.x, bottomRightEdge.y - r * 3 }, r, thickness, Theme::playerOneColor);
        
        // Bottom left and top right: teal triangles
        Vector2 bottomLeftEdge { 25, Constants::screenHeight - 25 };
        DrawTriangleGradient(
            { bottomLeftEdge.x, bottomLeftEdge.y - r * 4 },
            bottomLeftEdge,
            { bottomLeftEdge.x + r * 4, bottomLeftEdge.y },
            Theme::valueColor, Theme::separatorColor, Theme::dividerColor);

        Vector2 topRightEdge { Constants::screenWidth - 25, 25 };
        DrawTriangleGradient(
            topRightEdge,
            { topRightEdge.x - r * 4, topRightEdge.y },
            { topRightEdge.x, topRightEdge.y + r * 4 },
            Theme::valueColor, Theme::separatorColor, Theme::dividerColor);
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