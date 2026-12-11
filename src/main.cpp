#include "raylib.h"
#include "constants.hpp"
#include "player.hpp"
#include "ball.hpp"
#include <cstdlib>

int main()
{
    // Declare game entities
    Entities::Player player1 (true);
    Entities::Player player2 {false};
    Entities::Ball ball {};

    //Image gameIcon = LoadImage("/resources/logo.jpg"); // Doesn't work or I most likely don't know how to set this up

    // Initialize window
    InitWindow(Constants::screenWidth, Constants::screenHeight, "Pong");
    //SetWindowIcon(gameIcon);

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

            ball.HandleBallMovement(player1, player2);
            ball.Draw();

        EndDrawing();
    }

    // Cleanup
    CloseWindow();

    return EXIT_SUCCESS;
}
