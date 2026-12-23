#pragma once
#include "base-screen.hpp"
#include "game-settings.hpp"
#include "screens.hpp"

namespace UI 
{
    class SettingsScreen : public BaseScreen
    {
        private:
            Rectangle sectionBounds;

        public:
            SettingsScreen();
            void Draw(Screens& currentScreen, Gameplay::Settings& gameSettings);
    };
}