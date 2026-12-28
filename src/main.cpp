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
#include "cyber/style_cyber.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

namespace {

struct App {
    // Screens
    UI::HomeScreen home {};
    UI::GameScreen game {};
    UI::SettingsScreen settings {};
    UI::HelpScreen help {};
    UI::AboutScreen about {};

    // Application state
    UI::Screens currentScreen { UI::Screens::Home };
    Gameplay::Settings gameSettings {};

    void Frame()
    {
        BeginDrawing();
            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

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
};

} // namespace

int main()
{
    // static: must outlive main's stack frame on the web
    static App app;

    InitWindow(Constants::screenWidth, Constants::screenHeight, "Pong");
    GuiLoadStyleCyber();
    SetExitKey(KEY_NULL); // Prevent pressing Esc from closing the window

#ifdef __EMSCRIPTEN__
    // The browser calls us once per frame; we never block it.
    // 60 = same frame rate as desktop. This call does not return.
    emscripten_set_main_loop([] { app.Frame(); }, 60, 1);
#else
    // Initialize window
    Image gameIcon = LoadImage("resources/logo.png");
    ImageFormat(&gameIcon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8); // Ensure the pixel format is 32-bit RGBA 
    SetWindowIcon(gameIcon);
    SetTargetFPS(60);

    // Game loop
    while (!WindowShouldClose()) 
        app.Frame();

    // Cleanup
    UnloadImage(gameIcon);
    CloseWindow();
#endif

    return EXIT_SUCCESS;
}
