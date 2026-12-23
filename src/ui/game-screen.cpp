#include "game-screen.hpp"
#include "base-screen.hpp"
#include "constants.hpp"
#include "game-settings.hpp"
#include "player.hpp"
#include "raylib.h"
#include "screens.hpp"
#include "raygui.h"
#include <algorithm>

namespace UI 
{
    GameScreen::GameScreen() : BaseScreen(false)
    { }

    void GameScreen::ResetGame(float gameSettingBallSpeed)
    {
        this->player2.Reset(false);
        this->ball.Reset(gameSettingBallSpeed);
        this->player1.Reset(false);
        this->gameOver = false;
        this->gamePaused = false;
        this->roundWinner = Entities::WhichPlayer::None;
        this->roundPauseTimer = 0.0f;
        this->gameRound = 1;
    }

    void GameScreen::ResetRound(float gameSettingBallSpeed)
    {
        this->player2.Reset(true);
        this->ball.Reset(gameSettingBallSpeed);
        this->player1.Reset(true);
        this->gameOver = false;
        this->gamePaused = false;
        this->roundWinner = Entities::WhichPlayer::None;
        this->roundPauseTimer = 0.0f;
    }

    void GameScreen::DrawScreenSeparator()
    {
        Vector2 gameBottomLeft {0, Constants::GameScreenHeight};
        Vector2 gameBotomRight {Constants::GameScreenWidth, Constants::GameScreenHeight};

        DrawLineV(gameBottomLeft, gameBotomRight, BLACK);
    }

    void GameScreen::DrawPauseMenu(Screens& currentScreen, Gameplay::Settings& gameSettings)
    {
        Rectangle pauseMenuBounds {
            .x = Constants::screenWidth * 0.15f,
            .y = Constants::screenHeight * 0.1f,
            .width = Constants::screenHeight * 0.75f,
            .height = Constants::screenWidth * 0.55f
        };

        float leftOffset { pauseMenuBounds.width * 0.175f };
        float itemGap {48.0f};
        float maxWidth {Constants::UIBtnWidth * 5};

        if(GuiWindowBox(pauseMenuBounds, "PAUSE")) // If x is clicked reset gamePaused value
            this->gamePaused = false;

        // Resume btn
        bool resumeClicked = GuiButton(
            Rectangle { 
                pauseMenuBounds.x + leftOffset,
                pauseMenuBounds.y + itemGap,
                maxWidth,
                Constants::UIBtnHeight
            }, 
            GuiIconText(ICON_PLAYER_PLAY, "RESUME"));
        if (resumeClicked) this->gamePaused = false;

        // ball speed
        Rectangle settingsBounds {
            pauseMenuBounds.x + leftOffset,
            pauseMenuBounds.y + (itemGap*2) + 32,
            maxWidth,
            pauseMenuBounds.height * 0.45f
        };
        GuiGroupBox(settingsBounds, "BASIC SETTINGS");

        float ballSpeed { gameSettings.getBallSpeed() };
        GuiLabel(Rectangle {
            settingsBounds.x + itemGap, 
            settingsBounds.y + 24, 
            settingsBounds.width * 0.25f,
            16.0f 
        }, "Ball speed");
        DrawText(
            TextFormat("%.0f", ballSpeed), 
            settingsBounds.x + (settingsBounds.width - itemGap), 
            settingsBounds.y + 24, 
            16, DARKBLUE);
        GuiSliderBar(Rectangle {
            settingsBounds.x + itemGap,
            settingsBounds.y + 48,
            settingsBounds.width - (itemGap * 2),
            24
        }, "0", "1500", &ballSpeed, 0.0f, 1500.0f);
        gameSettings.setBallSpeed(ballSpeed);

        // Two player mode
        bool twoPlayerEnabled { gameSettings.get2PlayerModeEnabled() };
        GuiCheckBox(
            Rectangle{ 
                settingsBounds.x + itemGap, 
                settingsBounds.y + (itemGap * 2), 
                20, 
                20 }, 
            "Enable 2 Player Mode", 
            &twoPlayerEnabled);
        gameSettings.set2PlayerModeEnabled(twoPlayerEnabled);

        DrawLineV({settingsBounds.x + itemGap, settingsBounds.y + (itemGap * 2.8f)}, 
        {settingsBounds.x + (settingsBounds.width - itemGap), settingsBounds.y + (itemGap * 2.8f)},
             GRAY);

        GuiLabel(Rectangle {
            settingsBounds.x + itemGap, 
            settingsBounds.y + (itemGap * 3.0f),
            settingsBounds.width / 2,
            32}, 
            "Player 1 Controls : ");

        GuiLabel(Rectangle {
            settingsBounds.x + (settingsBounds.width - (itemGap*2)), 
            settingsBounds.y + (itemGap * 3.0f),
            settingsBounds.width / 2,
            32}, 
            "Up, Down");
        
        GuiLabel(Rectangle {
            settingsBounds.x + itemGap, 
            settingsBounds.y + (itemGap * 3.5f),
            settingsBounds.width / 2,
            32}, 
            "Player 2 Controls : ");

        GuiLabel(Rectangle {
            settingsBounds.x + (settingsBounds.width - (itemGap*2)), 
            settingsBounds.y + (itemGap * 3.5f),
            settingsBounds.width / 2,
            32}, 
            "W, S");

        // Back home btn
        bool backHomeClicked = GuiButton(
            Rectangle {
                pauseMenuBounds.x + leftOffset,
                (settingsBounds.y + settingsBounds.height) + 32,
                maxWidth,
                Constants::UIBtnHeight
            }, 
            GuiIconText(ICON_HOUSE, "BACK TO HOME"));
        if (backHomeClicked)
        {
            currentScreen = Screens::Home;
            this->ResetGame(gameSettings.getBallSpeed());
        }
    }

    void GameScreen::DrawScoreSection()
    {
        DrawScreenSeparator();

        DrawText("PLAYER ONE",
                Constants::GameScreenWidth - 216, 
                Constants::GameScreenHeight + 10, 
                32, DARKGREEN);
        DrawText(TextFormat("%d", player1.GetScore()),
            Constants::screenWidth - 156, 
            Constants::GameScreenHeight + 40, 
            36, DARKGREEN);

        bool pauseClicked = GuiButton(
            Rectangle {
                Constants::GameScreenWidth * 0.45,
                Constants::GameScreenHeight + 10,
                Constants::UIBtnWidth + 24,
                Constants::UIBtnHeight }, 
            GuiIconText(ICON_PLAYER_PAUSE, "PAUSE"));
        if (pauseClicked)
            this->gamePaused = true;
        GuiLabel(Rectangle {
            (Constants::GameScreenWidth * 0.45) - 24,
            Constants::GameScreenHeight + Constants::UIBtnHeight + 8,
            Constants::UIBtnWidth * 3,
            Constants::UIBtnHeight
            },  
            GuiIconText(ICON_TEXT_POPUP, "Press ESC to pause"));

        // DrawText(const char *text, int posX, int posY, int fontSize, Color color)
        GuiLabel(Rectangle {
            (Constants::GameScreenWidth * 0.45) - 8,
            Constants::GameScreenHeight + Constants::UIBtnHeight + 24,
            Constants::UIBtnWidth * 3,
            Constants::UIBtnHeight
            },  
            GuiIconText(ICON_CLOCK, TextFormat("Round %d",std::min(this->gameRound, Constants::MaxGameRounds))));

        DrawText("PLAYER TWO",
            0 + Constants::playerEdgeOffset, 
            Constants::GameScreenHeight + 10, 
            32, BLACK);
        DrawText(TextFormat("%d", player2.GetScore()),
            0 + Constants::playerEdgeOffset, 
            Constants::GameScreenHeight + 40, 
            36, BLACK);
    }

    void GameScreen::HandleScoring(float gameSettingBallSpeed)
    {
        Vector2 ballPos = this->ball.GetPos();
        float radius = this->ball.GetBallRadius();

        if (ballPos.x == 0)
        {
            this->player1.IncrementScore();
            this->ball.Reset(gameSettingBallSpeed);
            this->roundWinner = Entities::WhichPlayer::Two;
        }
        else if (ballPos.x == Constants::screenWidth - ball.GetBallRadius())
        {
            this->player2.IncrementScore();
            this->ball.Reset(gameSettingBallSpeed);
            this->roundWinner = Entities::WhichPlayer::One;
        }
    }

    void GameScreen::HandleGameOver(Screens& currentScreen, float gameSettingBallSpeed)
    {
        if (this->gameRound == Constants::MaxGameRounds + 1)
        {
            // stop the ball 
            ball.SetVelocity({0.0f, 0.0f });
            ball.SetPos({Constants::GameScreenWidth / 2.0f, Constants::GameScreenHeight / 2.0f});
            Rectangle rec {Constants::GameScreenWidth / 4.0f,
                    Constants::GameScreenHeight / 3.0, 
                    Constants::GameScreenWidth / 2.0f,
                Constants::GameScreenHeight / 3.0f};
            
            const char* message;
            if (player1.GetScore() > player2.GetScore())
                message = "Player 1 won this game [^~^]";
            else if (player2.GetScore() > player1.GetScore())
                message = "Player 2 won this game [^~^]";
            else
                message = "It's a draw!";

            int btnActive {0};
            int anyBtnPressed = GuiMessageBox(rec, 
                "Game Over", message,
                "BACK T0 MENU;RESTART", &btnActive);

            if (btnActive == 1) // if x or back to menu is clicked 
            {
                currentScreen = UI::Screens::Home;
                ResetGame(gameSettingBallSpeed);
            }
            else if (btnActive == 2) // if restart is clicked
            {
                ResetGame(gameSettingBallSpeed);
            }
            else if (btnActive == 0 && anyBtnPressed == 1) // if x is pressed
            {
                currentScreen = UI::Screens::Home;
                ResetGame(gameSettingBallSpeed);
            }
            
        }
    }

    void GameScreen::DrawRoundPauseMenu(Screens& currentScreen, float gameSettingBallSpeed)
    {
        Rectangle rec {Constants::GameScreenWidth / 4.0f,
                    Constants::GameScreenHeight / 3.0, 
                    Constants::GameScreenWidth / 2.0f,
                Constants::GameScreenHeight / 3.0f};
            
            const char* message;
            if (player1.GetScore() > player2.GetScore())
                message = TextFormat("Player 1 won this round [^~^] \n Proceeding in %.0f", this->roundPauseTimer);
            else if (player2.GetScore() > player1.GetScore())
                message = TextFormat("Player 2 won this round [^~^] \n Proceeding in %.0f", this->roundPauseTimer);
            else
                message = TextFormat("It's a draw! \n Proceeding in %.0f", this->roundPauseTimer);

            int btnActive {0};
            int anyBtnPressed = GuiMessageBox(rec, 
                TextFormat("Round %d Completed",this->gameRound), message,
                "BACK T0 MENU;PROCEED", &btnActive);

            if (btnActive == 1) // if back to menu is clicked 
            {
                currentScreen = UI::Screens::Home;
                ResetGame(gameSettingBallSpeed);
            }
            else if (btnActive == 2) // if PROCEED is clicked
            {
                this->ResetRound(gameSettingBallSpeed);
                ++this->gameRound;
            }
            else if (btnActive == 0 && anyBtnPressed == 1) // if x is pressed
            {
                this->ResetRound(gameSettingBallSpeed);
                ++this->gameRound;
            }
    }

    void GameScreen::Draw(Screens& currentScreen, Gameplay::Settings& gameSettings)
    {
        if (IsKeyPressed(KEY_ESCAPE)) // Implement toggle behaviour
        {
            this->gamePaused = !this->gamePaused;
        }

        float gameSettingBallSpeed {gameSettings.getBallSpeed()};

        player1.Draw();
        player1.HandleInput(gameSettings.getPlayerSpeed(Entities::WhichPlayer::One),
             this->gamePaused);
        player2.Draw();
        player2.HandleAI(ball.GetPos(), gameSettings.get2PlayerModeEnabled(), 
            gameSettings.getPlayerSpeed(Entities::WhichPlayer::Two), this->gamePaused);
        
        ball.HandleMotion(player1, player2, gameSettingBallSpeed, this->gamePaused);
        ball.Draw();
        this->DrawScoreSection();
        this->HandleScoring(gameSettingBallSpeed);

        // Stall the game for like 3 seconds
        if (this->roundWinner == Entities::WhichPlayer::One || this->roundWinner == Entities::WhichPlayer::Two)
        {
            // stop the ball 
            ball.SetVelocity({0.0f, 0.0f });
            ball.SetPos({Constants::GameScreenWidth / 2.0f, Constants::GameScreenHeight / 2.0f});
            DrawRoundPauseMenu(currentScreen, gameSettingBallSpeed);

            roundPauseTimer += GetFrameTime();

            if (roundPauseTimer >= roundPauseDuration ||  IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
            {
                this->ResetRound(gameSettingBallSpeed);
                ++this->gameRound;
            }
        }

        this->HandleGameOver(currentScreen, gameSettingBallSpeed);

        if (this->gamePaused) // DONE LAST to ensure that it appears on top of the game
        {
            this->DrawPauseMenu(currentScreen, gameSettings);
        }
    }
}