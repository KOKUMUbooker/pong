#include "game-screen.hpp"
#include "base-screen.hpp"
#include "constants.hpp"
#include "game-settings.hpp"
#include "player.hpp"
#include "raylib.h"
#include "screens.hpp"
#include "raygui.h"

namespace UI 
{
    GameScreen::GameScreen() : BaseScreen(false)
    { }

    void GameScreen::ResetGame(float gameSettingBallSpeed)
    {
        this->player2.Reset();
        this->ball.Reset(gameSettingBallSpeed);
        this->player1.Reset();
        this->gameOver = false;
        this->gamePaused = false;
    }

    void GameScreen::DrawScreenSeparator()
    {
        Vector2 gameBottomLeft {0, Constants::GameScreenHeight};
        Vector2 gameBotomRight {Constants::GameScreenWidth, Constants::GameScreenHeight};

        DrawLineV(gameBottomLeft, gameBotomRight, BLACK);
    }

    bool GameScreen::CheckGameOver()
    {
        bool gameOver {false};
        Vector2 pos {ball.GetPos()};
        // if ( !(pos.x > player2.GetBallHitPointOnXAxis() && pos.x < player1.GetBallHitPointOnXAxis()) )
        if (pos.x == 0 || pos.x == (Constants::GameScreenWidth - ball.GetBallRadius()))
        {
            gameOver = true;
            //std::cout << "GAME OVER\n";
        }

        return gameOver;
    }
    
    void GameScreen::DrawPauseMenu(Screens& currentScreen)
    {
        Rectangle pauseMenuBounds {
            .x = Constants::screenWidth * 0.175f,
            .y = Constants::screenHeight * 0.1f,
            .width = Constants::screenHeight * 0.75f,
            .height = Constants::screenWidth * 0.65f
        };

        if(GuiWindowBox(pauseMenuBounds, "PAUSE"))
            this->gamePaused = false;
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

        DrawText("PLAYER TWO",
            0 + Constants::playerEdgeOffset, 
            Constants::GameScreenHeight + 10, 
            32, BLACK);
        DrawText(TextFormat("%d", player2.GetScore()),
            0 + Constants::playerEdgeOffset, 
            Constants::GameScreenHeight + 40, 
            36, BLACK);
    }

    void GameScreen::HandleGameOver(Screens& currentScreen, float gameSettingBallSpeed)
    {
        if (gameOver != true)
        {
            gameOver = CheckGameOver();
        }
            
        if (gameOver)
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

    void GameScreen::Draw(Screens& currentScreen, Gameplay::Settings& gameSettings)
    {
        if (IsKeyPressed(KEY_ESCAPE)) // Implement toggle behaviour
        {
            this->gamePaused = !this->gamePaused;
        }

        player1.Draw();
        player1.HandleInput(gameSettings.getPlayerSpeed(Entities::WhichPlayer::One),
             this->gamePaused);
        player2.Draw();
        player2.HandleAI(ball.GetPos(), gameSettings.get2PlayerModeEnabled(), 
            gameSettings.getPlayerSpeed(Entities::WhichPlayer::Two), this->gamePaused);
        
        ball.HandleMotion(player1, player2, gameSettings.getBallSpeed(), this->gamePaused);
        ball.Draw();
        this->HandleGameOver(currentScreen, gameSettings.getBallSpeed());
        this->DrawScoreSection();

        if (this->gamePaused) // DONE LAST to ensure that it appears on top of the game
        {
            this->DrawPauseMenu(currentScreen);
        }
    }
}