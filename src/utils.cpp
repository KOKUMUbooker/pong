#include "utils.hpp"
#include "player.hpp"
#include <iostream>
#include "constants.hpp"
#include "raylib.h"
#include "raygui.h"
#include "screens.hpp"

namespace Utils 
{
    void PrintPlayerHitpoint(Entities::PlayerHitPoint hitPoint)
    {
        if (hitPoint == Entities::PlayerHitPoint::Top)
            std::cout << "Hit Top \n";
        else if (hitPoint == Entities::PlayerHitPoint::Bottom)  
            std::cout << "Hit Bottom \n";
        else 
            std::cout << "Hit Center \n";
    }

    bool CheckGameOver(float ballXPos, float ballRadius)
    {
        bool gameOver {false};
        // if ( !(pos.x > player2.GetBallHitPointOnXAxis() && pos.x < player1.GetBallHitPointOnXAxis()) )
        if (ballXPos == 0 || ballXPos == (Constants::GameScreenWidth - ballRadius))
        {
            gameOver = true;
            //std::cout << "GAME OVER\n";
        }

        return gameOver;
    }

    void DrawGameScreenDivider()
    {
        Vector2 gameBottomLeft {0, Constants::GameScreenHeight};
        Vector2 gameBotomRight {Constants::GameScreenWidth, Constants::GameScreenHeight};

        DrawLineV(gameBottomLeft, gameBotomRight, BLACK);
    }

    void DrawBottomGameSection(int Player1Score, int player2Score)
    {
        DrawGameScreenDivider();

        DrawText("PLAYER 1",
                Constants::screenWidth - 156, 
                Constants::GameScreenHeight + 10, 
                32, DARKGREEN);
            DrawText(TextFormat("%d", Player1Score),
                Constants::screenWidth - 156, 
                Constants::GameScreenHeight + 40, 
                36, DARKGREEN);

            DrawText("PLAYER 2",
                0 + Constants::playerEdgeOffset, 
                Constants::GameScreenHeight + 10, 
                32, BLACK);
            DrawText(TextFormat("%d", player2Score),
                0 + Constants::playerEdgeOffset, 
                Constants::GameScreenHeight + 40, 
                36, BLACK);
    }

    void RestartGame(bool& gameOver, Entities::Player& player1, Entities::Player& player2, Entities::Ball& ball)
    {
        player2.Reset();
        ball.Reset();
        player1.Reset();
        gameOver = false;
    }

    void HandleGameover(UI::Screens& currentScreen ,bool& gameOver,Entities::Player& player1, Entities::Player& player2, Entities::Ball& ball)
    {
        if (gameOver != true)
            {
                gameOver = CheckGameOver(ball.GetPos().x, ball.GetBallRadius());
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
                    RestartGame(gameOver, player1, player2, ball);
                }
                else if (btnActive == 2) // if restart is clicked
                {
                    RestartGame(gameOver, player1, player2, ball);
                }
                else if (btnActive == 0 && anyBtnPressed == 1) // if x is pressed
                {
                    currentScreen = UI::Screens::Home;
                    RestartGame(gameOver, player1, player2, ball);
                }
                
            }
    }

}