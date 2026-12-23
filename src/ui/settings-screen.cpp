#include "settings-screen.hpp"
#include "constants.hpp"
#include "player.hpp"
#include "raylib.h"
#include "screens.hpp"
#include "raygui.h"

namespace UI 
{
    SettingsScreen::SettingsScreen() : BaseScreen(true)
    {
        this->sectionBounds = Rectangle {
            .x = Constants::screenWidth * 0.125f,
            .y = Constants::screenHeight * 0.15f,
            .width = Constants::screenWidth * 0.75f,
            .height = Constants::screenHeight * 0.7f
        };
    }

    void SettingsScreen::Draw(Screens& currentScreen, Gameplay::Settings& gameSettings)
    {
        this->DrawBackNav(currentScreen, Screens::Home);
        GuiGroupBox(this->sectionBounds, "SETTINGS");

        float leftOffset {40.0f};
        float itemGap {48.0f};
        
        // Two player mode
        bool twoPlayerEnabled { gameSettings.get2PlayerModeEnabled() };
        GuiCheckBox(
            Rectangle{ 
                this->sectionBounds.x + leftOffset, 
                this->sectionBounds.y + itemGap, 
                20, 
                20 }, 
            "Enable 2 Player Mode", 
            &twoPlayerEnabled);
        gameSettings.set2PlayerModeEnabled(twoPlayerEnabled);

        // ball speed
        float ballSpeed { gameSettings.getBallSpeed() };
        GuiLabel(Rectangle {
            this->sectionBounds.x + leftOffset, 
            this->sectionBounds.y + (itemGap*2) + 24, 
            this->sectionBounds.width / 2,
            16.0f 
        }, "Ball speed");
        DrawText(
            TextFormat("%.0f", ballSpeed), 
            this->sectionBounds.x + (this->sectionBounds.width - leftOffset), 
            this->sectionBounds.y + (itemGap*2) + 24, 
            16, DARKBLUE);
        GuiSliderBar(Rectangle {
            this->sectionBounds.x + leftOffset,
            this->sectionBounds.y + (itemGap*2) + 48,
            this->sectionBounds.width * 0.85f,
            24
        }, "0", "1000", &ballSpeed, 0.0f, 1000.0f);
        gameSettings.setBallSpeed(ballSpeed);

        // player 1 speed
        float player1Speed {gameSettings.getPlayerSpeed(Entities::WhichPlayer::One)};
        GuiLabel(
        Rectangle {
            this->sectionBounds.x + leftOffset, 
            this->sectionBounds.y + (itemGap*4) + 24,
            this->sectionBounds.width / 2,
            16.0f },
         "Player 1 speed");
        DrawText(
            TextFormat("%.0f", player1Speed), 
            this->sectionBounds.x + (this->sectionBounds.width - leftOffset), 
            this->sectionBounds.y + (itemGap*4) + 24, 
            16, DARKBLUE);
        GuiSliderBar(Rectangle {
            this->sectionBounds.x + leftOffset,
            this->sectionBounds.y + (itemGap*5),
            this->sectionBounds.width * 0.85f,
            24
        }, "50", "1000", &player1Speed, 50.0f, 1000.0f);
        gameSettings.setPlayerSpeed(Entities::WhichPlayer::One, player1Speed);

        // player 2 speed
        float player2Speed {gameSettings.getPlayerSpeed(Entities::WhichPlayer::Two)};
        GuiLabel(Rectangle {
            this->sectionBounds.x + leftOffset, 
            this->sectionBounds.y + (itemGap*6) + 24, 
            this->sectionBounds.width / 2,
            16.0f 
        }, "Player 2 speed");
        DrawText(
            TextFormat("%.0f", player2Speed), 
            this->sectionBounds.x + (this->sectionBounds.width - leftOffset), 
            this->sectionBounds.y + (itemGap*6) + 24, 
            16, DARKBLUE);
        GuiSliderBar(Rectangle {
            this->sectionBounds.x + leftOffset,
            this->sectionBounds.y + (itemGap*7),
            this->sectionBounds.width * 0.85f,
            24
        }, "50", "1000", &player2Speed, 50.0f, 1000.0f);
        gameSettings.setPlayerSpeed(Entities::WhichPlayer::Two, player2Speed);


        // Actions
        bool resetClicked = GuiLabelButton(Rectangle 
        {
            this->sectionBounds.x + leftOffset,
            this->sectionBounds.y + (itemGap*9),
            Constants::UIBtnWidth,
            Constants::UIBtnHeight
        }, "RESET");
        if (resetClicked)
            gameSettings.ResetSettings();

        bool doneClicked = GuiButton(Rectangle 
        {
            this->sectionBounds.x + (this->sectionBounds.width - Constants::UIBtnWidth) - leftOffset,
            this->sectionBounds.y + (itemGap*9),
            Constants::UIBtnWidth,
            Constants::UIBtnHeight
        }, "DONE");
        if (doneClicked)
            currentScreen = UI::Screens::Home;
    }
}