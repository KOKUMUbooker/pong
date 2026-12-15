#include "raylib.h"
#include "constants.hpp"
#include "player.hpp"
#include "ball.hpp"
#include <cstdlib>
#include "utils.hpp"

int main()
{
    // Declare game entities
    Entities::Player player1 (true);
    Entities::Player player2 {false};
    Entities::Ball ball {};

    Image gameIcon = LoadImage("resources/logo.png");  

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
            bool gameOver = Utils::CheckGameOver(ball.GetPos().x, ball.GetBallRadius());
            if (gameOver)
            {
                player2.Reset();
                ball.Reset();
                player1.Reset();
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
