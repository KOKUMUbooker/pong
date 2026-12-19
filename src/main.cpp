#include "raylib.h"
#include "constants.hpp"
#include "player.hpp"
#include "ball.hpp"
#include <cstdlib>
#include "utils.hpp"
#include "screens.hpp"
#include "home-screen.hpp"
#include "settings-screen.hpp"
#include "about-screen.hpp"
#include "help-screen.hpp"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

int main()
{
    // Declare game entities
    Entities::Player player1 (true);
    Entities::Player player2 {false};
    Entities::Ball ball {};
    
    // Screens
    UI::HomeScreen home {};
    UI::SettingsScreen settings {};
    UI::HelpScreen help {};
    UI::AboutScreen about {};
    
    Image gameIcon = LoadImage("resources/logo.png"); 
    // Ensure the pixel format is 32-bit RGBA 
    ImageFormat(&gameIcon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    
    // Game state
    UI::Screens currentScreen { UI::Screens::Home };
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

            switch (currentScreen) {
                case UI::Home:
                    home.Draw(currentScreen);
                    break;

                case UI::GameScreen:
                    player1.Draw();
                    player1.HandleInput();
                    player2.Draw();
                    player2.HandleAI(ball.GetPos());
                    //player2.TempPlayer2HandleInput(); // TODO: Remember to remove this as this will have its own AI
                    
                    ball.HandleMotion(player1, player2);
                    ball.Draw();
                    Utils::HandleGameover(currentScreen ,gameOver, player1, player2, ball);
                    Utils::DrawBottomGameSection(player1.GetScore(), player2.GetScore());
                    break;

                case UI::Settings:
                    settings.Draw(currentScreen);
                    break;

                case UI::Help:
                    help.Draw(currentScreen);
                    break;

                case UI::About:
                    about.Draw(currentScreen);
                    break;
            }

           

        EndDrawing();
    }

    // Cleanup
    UnloadImage(gameIcon);
    CloseWindow();

    return EXIT_SUCCESS;
}
