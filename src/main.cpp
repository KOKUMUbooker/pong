#include "raylib.h"
#include "constants.hpp"
#include "player.hpp"
#include "ball.hpp"
#include <cstdlib>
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

            player1.Draw();
            player1.HandleInput();
            player2.Draw();
            player2.HandleAI(ball.GetPos());
            //player2.TempPlayer2HandleInput(); // TODO: Remember to remove this as this will have its own AI
            
            ball.HandleMotion(player1, player2);
            ball.Draw();
            Utils::HandleGameover(gameOver, player1, player2, ball);

            Utils::DrawBottomGameSection(player1.GetScore(), player2.GetScore());

        EndDrawing();
    }

    // Cleanup
    UnloadImage(gameIcon);
    CloseWindow();

    return EXIT_SUCCESS;
}
