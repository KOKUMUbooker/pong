
#include "raylib.h"

int main()
{
    // Initialize window
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Pong - Build Test");

    // Ball properties
    Vector2 ballPosition = {
        screenWidth / 2.0f,
        screenHeight / 2.0f
    };

    const float ballRadius = 12.0f;
    const float ballSpeed = 300.0f;

    SetTargetFPS(60);

    // Game loop
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        // Handle input
        if (IsKeyDown(KEY_RIGHT))
            ballPosition.x += ballSpeed * deltaTime;

        if (IsKeyDown(KEY_LEFT))
            ballPosition.x -= ballSpeed * deltaTime;

        if (IsKeyDown(KEY_UP))
            ballPosition.y -= ballSpeed * deltaTime;

        if (IsKeyDown(KEY_DOWN))
            ballPosition.y += ballSpeed * deltaTime;

        // Render
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawText("PONG - BUILD SUCCESSFUL!",
                     220, 40, 24, DARKGRAY);

            DrawCircleV(ballPosition, ballRadius, MAROON);

            DrawText("Use arrow keys to move the ball",
                     235, 400, 18, GRAY);

        EndDrawing();
    }

    // Cleanup
    CloseWindow();

    return 0;
}
