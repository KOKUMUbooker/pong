#include "raylib.h"
#include "constants.hpp"
#include "player.hpp"
#include "ball.hpp"
#include <cstdlib>
#include <iostream>
#include "utils.hpp"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

int main()
{
    // Declare game entities
    Entities::Player player1 (true);
    Entities::Player player2 {false};
    Entities::Ball ball {};

    Image gameIcon = LoadImage("resources/logo.png"); 
    bool gameOver {false};

    // Initialize window
    InitWindow(Constants::screenWidth, Constants::screenHeight, "Pong");
    SetWindowIcon(gameIcon);

    SetTargetFPS(60);

    // Game loop
    while (!WindowShouldClose())
    {
        // Render
        BeginDrawing();

            ClearBackground(RAYWHITE);

            Utils::DrawGameScreenDivider();

            player1.Draw();
            player1.HandleInput();
            player2.Draw();
            player2.HandleAI(ball.GetPos());
            //player2.TempPlayer2HandleInput(); // TODO: Remember to remove this as this will have its own AI
            
            ball.HandleMotion(player1, player2);
            ball.Draw();
            if (gameOver != true)
            {
                gameOver = Utils::CheckGameOver(ball.GetPos().x, ball.GetBallRadius());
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
                int btnActive {0};
                int res = GuiMessageBox(rec, 
                    "Game Over", 
                    TextFormat("Player %d won has won this game [^~^]", player1.GetScore() > player2.GetScore() ? 1 : 2), 
                    "BACK T0 MENU\nRESTART", &btnActive);
                if (res != 0)
                    std::cout << "Res : " << res << " btnActive : " << btnActive << "\n";

                if (btnActive == 2) // if restart is clicked
                {
                    player2.Reset();
                    ball.Reset();
                    player1.Reset();
                    gameOver = false;
                } 
                else if (btnActive == 0 || btnActive == 1) // if x or back to menu is clicked 
                {
                 // TODO: Implement this UI
                }
                
            }

            DrawText("PLAYER 1",
                Constants::screenWidth - 156, 
                Constants::GameScreenHeight + 10, 
                32, DARKGREEN);
            DrawText(TextFormat("%d",player1.GetScore()),
                Constants::screenWidth - 156, 
                Constants::GameScreenHeight + 40, 
                36, DARKGREEN);

            DrawText("PLAYER 2",
                0 + Constants::playerEdgeOffset, 
                Constants::GameScreenHeight + 10, 
                32, BLACK);
            DrawText(TextFormat("%d",player2.GetScore()),
                0 + Constants::playerEdgeOffset, 
                Constants::GameScreenHeight + 40, 
                36, BLACK);

        EndDrawing();
    }

    // Cleanup
    UnloadImage(gameIcon);
    CloseWindow();

    return EXIT_SUCCESS;
}
