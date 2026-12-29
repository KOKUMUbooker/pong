#include "about-screen.hpp"
#include "base-screen.hpp"
#include "constants.hpp"
#include "raylib.h"
#include "screens.hpp"
#include "raygui.h"
#include "theme.hpp"

namespace UI 
{
    AboutScreen::AboutScreen() : BaseScreen(true)
    {
        this->sectionBounds = Rectangle {
            .x = Constants::screenWidth * 0.125f,
            .y = Constants::screenHeight * 0.1f,
            .width = Constants::screenWidth * 0.75f,
            .height = Constants::screenHeight * 0.8f
        };
    } 

    void AboutScreen::DrawDivider(float leftOffset, float YOffset)
    {
        DrawLineV({this->sectionBounds.x + leftOffset, this->sectionBounds.y + YOffset }, 
            {this->sectionBounds.x + (this->sectionBounds.width - leftOffset), this->sectionBounds.y + YOffset}, 
            Theme::dividerColor);  
    }

    void AboutScreen::DrawTechPills(float width ,float XOffset, float itemGap, const char* text)
    {
        float pillWidth {this->sectionBounds.width * 0.15f};
        Rectangle rec {this->sectionBounds.x + XOffset, 
            this->sectionBounds.y + (itemGap* 7.25f),
            width, 24};
        DrawRectangleRoundedLines(rec, 0.5f, 8, Theme::dividerColor);
        GuiLabel(Rectangle {
            rec.x + (width * 0.35f),
            rec.y + 4,
            width,
            16
        }, text);
    }

    bool AboutScreen::DrawDevActions(float width ,float XOffset, float itemGap, const char* text)
    {
        return GuiButton(Rectangle {
            this->sectionBounds.x + XOffset, 
            this->sectionBounds.y + (itemGap * 10.0f),
            width,
            32
            }, 
            text);
    }

    void AboutScreen::Draw(Screens& currentScreen)
    {
        this->DrawBackNav(currentScreen, Screens::Home);
        GuiGroupBox(this->sectionBounds, "ABOUT");

        float leftOffset {40.0f};
        float itemGap {48.0f};
        float maxWidth {this->sectionBounds.width * 0.85f};

        GuiLabel(
            Rectangle {
                this->sectionBounds.x + leftOffset,
                this->sectionBounds.y + (itemGap/2),
                maxWidth,
                Constants::UIBtnHeight
        }, GuiIconText(ICON_PLAYER_PLAY, "The Game"));

        DrawDivider(leftOffset, itemGap * 1.5f);

        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 1.75f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "A single and two-player arcade game inspired by the original Pong.");
        
        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 2.25f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "Challenge a friend or AI, master your timing, and be the first to reach the winning score.");

        GuiLabel(
            Rectangle {
                this->sectionBounds.x + leftOffset,
                this->sectionBounds.y + (itemGap* 3.0f),
                maxWidth,
                Constants::UIBtnHeight
        }, GuiIconText(ICON_SUITCASE, "Game Objective"));

        DrawDivider(leftOffset, itemGap * 4.0f);

        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 4.25f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "A full game consists of 5 rounds.");
        
         GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 4.75f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "A player wins a round if they hit the ball out of reach of the opponent.");

         GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 5.25f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "After completing the 5 rounds, the player with the highest points wins.");

        GuiLabel(
            Rectangle {
                this->sectionBounds.x + leftOffset,
                this->sectionBounds.y + (itemGap* 6.0f),
                maxWidth,
                Constants::UIBtnHeight
        }, GuiIconText(ICON_BURGER_MENU, "Built with"));

        DrawDivider(leftOffset, itemGap * 7.0f);

        float pillWidth {this->sectionBounds.width * 0.15f};
        DrawTechPills(pillWidth, itemGap, itemGap, "C++");
        DrawTechPills(pillWidth, (itemGap* 3), itemGap, "Raylib");
        DrawTechPills(pillWidth, (itemGap* 5), itemGap, "Raygui");
        DrawTechPills(pillWidth, (itemGap* 7), itemGap, "Cmake");

        GuiLabel(
        Rectangle {
                this->sectionBounds.x + leftOffset,
                this->sectionBounds.y + (itemGap* 8.0f),
                maxWidth,
                Constants::UIBtnHeight
        }, GuiIconText(ICON_TARGET, "Developer"));

        DrawDivider(leftOffset, itemGap * 9.0f);

        GuiLabel(Rectangle {
            this->sectionBounds.x + itemGap, 
            this->sectionBounds.y + (itemGap * 9.25f),
            (this->sectionBounds.width - (leftOffset*2)),
            32}, 
            "Developed by Booker Okumu.");

        float devActionsWidth {this->sectionBounds.width * 0.25f};
        bool devGitClicked = DrawDevActions(devActionsWidth, itemGap, 
            itemGap, GuiIconText(ICON_INFO_BOX, "Developer github"));
        if (devGitClicked)
            OpenURL(this->devDetails.devGitHub);

        bool devSiteClicked = DrawDevActions(devActionsWidth, itemGap * 4.5, 
            itemGap, GuiIconText(ICON_CAMERA, "Developer site"));
        if (devSiteClicked)
            OpenURL(this->devDetails.devSite);

        bool sourceCodeClicked = DrawDevActions(devActionsWidth, itemGap * 8, 
            itemGap, GuiIconText(ICON_FILETYPE_CODE_C, "Source code"));
        if (sourceCodeClicked)
            OpenURL(this->devDetails.sourceCode);
    }
}