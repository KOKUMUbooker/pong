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

    // Initialize window
    InitWindow(Constants::screenWidth, Constants::screenHeight, "Pong");

    SetTargetFPS(60);

    // Game loop
    while (!WindowShouldClose())
    {
        //float deltaTime = GetFrameTime();

        // Render
        BeginDrawing();

            ClearBackground(RAYWHITE);
            ball.Draw();

            player1.Draw();
            player2.Draw();

        EndDrawing();
    }

    // Cleanup
    CloseWindow();

    return EXIT_SUCCESS;
}
