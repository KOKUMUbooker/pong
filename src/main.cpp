#include "game-settings.hpp"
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
    
    // Application state
    UI::Screens currentScreen { UI::Screens::Home };
    Gameplay::Settings gameSettings {};
    
    // Initialize window
    InitWindow(Constants::screenWidth, Constants::screenHeight, "Pong");
    SetWindowIcon(gameIcon);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL); // Prevent presing Esc btn from closing window

    // Game loop
    while (!WindowShouldClose())
    {
        // Render
        BeginDrawing();

            ClearBackground(RAYWHITE);

            switch (currentScreen) {
                case UI::Screens::Home:
                    home.Draw(currentScreen);
                    break;

                case UI::Screens::Game:
                    game.Draw(currentScreen, gameSettings);
                    break;

                case UI::Screens::Settings:
                    settings.Draw(currentScreen, gameSettings);
                    break;

                case UI::Screens::Help:
                    help.Draw(currentScreen);
                    break;

                case UI::Screens::About:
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
