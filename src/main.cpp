#include "raylib.h"
#include "constants.hpp"
#include <cstdlib>
#include "screens.hpp"
#include "home-screen.hpp"
#include "settings-screen.hpp"
#include "about-screen.hpp"
#include "help-screen.hpp"
#include "game-screen.hpp"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

int main()
{
    // Screens
    UI::HomeScreen home {};
    UI::GameScreen game {};
    UI::SettingsScreen settings {};
    UI::HelpScreen help {};
    UI::AboutScreen about {};
    
    Image gameIcon = LoadImage("resources/logo.png"); 
    // Ensure the pixel format is 32-bit RGBA 
    ImageFormat(&gameIcon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    
    // Current screen state
    UI::Screens currentScreen { UI::Screens::Home };
    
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

                case UI::Game:
                    game.Draw(currentScreen);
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
