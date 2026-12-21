#include "game-screen.hpp"
#include "base-screen.hpp"
#include "player.hpp"
#include "raylib.h"
#include "screens.hpp"
#include "raygui.h"

namespace UI 
{
    GameScreen::GameScreen() : BaseScreen(false)
    { }

    void GameScreen::ResetGame()
    {
        this->player2.Reset();
        this->ball.Reset();
        this->player1.Reset();
        this->gameOver = false;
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

    void GameScreen::DrawScoreSection()
    {
        DrawScreenSeparator();

        DrawText("PLAYER 1",
                Constants::screenWidth - 156, 
                Constants::GameScreenHeight + 10, 
                32, DARKGREEN);
        DrawText(TextFormat("%d", player1.GetScore()),
            Constants::screenWidth - 156, 
            Constants::GameScreenHeight + 40, 
            36, DARKGREEN);

        DrawText("PLAYER 2",
            0 + Constants::playerEdgeOffset, 
            Constants::GameScreenHeight + 10, 
            32, BLACK);
        DrawText(TextFormat("%d", player2.GetScore()),
            0 + Constants::playerEdgeOffset, 
            Constants::GameScreenHeight + 40, 
            36, BLACK);
    }

    void GameScreen::HandleGameOver(Screens& currentScreen)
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
                ResetGame();
            }
            else if (btnActive == 2) // if restart is clicked
            {
                ResetGame();
            }
            else if (btnActive == 0 && anyBtnPressed == 1) // if x is pressed
            {
                currentScreen = UI::Screens::Home;
                ResetGame();
            }
            
        }
    }


    void GameScreen::Draw(Screens& currentScreen, Gameplay::Settings& gameSettings)
    {
        player1.Draw();
        player1.HandleInput();
        player2.Draw();
        player2.HandleAI(ball.GetPos());
        //player2.TempPlayer2HandleInput(); // TODO: Remember to remove this as this will have its own AI
        
        ball.HandleMotion(player1, player2);
        ball.Draw();
        HandleGameOver(currentScreen);
        DrawScoreSection();
    }
}