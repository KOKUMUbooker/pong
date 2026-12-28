#include "help-screen.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "screens.hpp"
#include "raygui.h"
#include "theme.hpp"

namespace UI 
{
    HelpScreen::HelpScreen() : BaseScreen(true)
    {
        this->sectionBounds = Rectangle {
            .x = Constants::screenWidth * 0.125f,
            .y = Constants::screenHeight * 0.15f,
            .width = Constants::screenWidth * 0.75f,
            .height = Constants::screenHeight * 0.7f
        };
    }

    void HelpScreen::DrawDivider(float leftOffset, float YOffset)
    {
      DrawLineV({this->sectionBounds.x + leftOffset, this->sectionBounds.y + YOffset }, 
            {this->sectionBounds.x + (this->sectionBounds.width - leftOffset), this->sectionBounds.y + YOffset}, 
            Theme::dividerColor);  
    }

    void HelpScreen::Draw(Screens& currentScreen)
    {
        this->DrawBackNav(currentScreen, Screens::Home);

        float leftOffset {40.0f};
        float itemGap {48.0f};
        float maxWidth {this->sectionBounds.width * 0.85f};
        GuiGroupBox(this->sectionBounds, "HELP");
        GuiLabel(
            Rectangle {
                this->sectionBounds.x + leftOffset,
                this->sectionBounds.y + (itemGap/2),
                maxWidth,
                Constants::UIBtnHeight
        }, GuiIconText(ICON_PLAYER_PLAY, "Gameplay controls"));

        DrawDivider(leftOffset, itemGap * 1.5f);

        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 2.0f),
            this->sectionBounds.width / 2,
            32}, 
            "Player 1 Controls : ");

        GuiLabel(Rectangle {
            this->sectionBounds.x + (this->sectionBounds.width - (itemGap*2)), 
            this->sectionBounds.y + (itemGap * 2.0f),
            this->sectionBounds.width / 2,
            32}, 
            "Up, Down");
        
        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 2.5f),
            this->sectionBounds.width / 2,
            32}, 
            "Player 2 Controls : ");

        GuiLabel(Rectangle {
            this->sectionBounds.x + (this->sectionBounds.width - (itemGap*2)), 
            this->sectionBounds.y + (itemGap * 2.5f),
            this->sectionBounds.width / 2,
            32}, 
            "W, S");

        GuiLabel(
            Rectangle {
                this->sectionBounds.x + leftOffset,
                this->sectionBounds.y + (itemGap*3.5f),
                maxWidth,
                Constants::UIBtnHeight
        }, GuiIconText(ICON_INFO_BOX, "Tips"));

        DrawDivider(leftOffset, itemGap * 4.5f);

        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 5.0f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "- Press BACKSPACE to navigate back to the previous screen.");

        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 5.5f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "- While in the Game screen, hit ESC to bring up pause menu.");

        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 6.0f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "- You can edit the Ball speed and even toggle 2 player mode while actively playing.");

        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 6.5f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "- After every round the ball speed increases by a value of 50.");

        bool doneClicked = GuiButton(
            Rectangle {
                this->sectionBounds.x + (this->sectionBounds.width - (leftOffset * 2)),
                this->sectionBounds.y + (this->sectionBounds.height - (itemGap * 1.25f)),
                Constants::UIBtnWidth,
                Constants::UIBtnHeight
            }, "DONE");
        if (doneClicked)
            currentScreen = Screens::Home;
    }
}