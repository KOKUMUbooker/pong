#pragma once
#include "screens.hpp"

namespace UI 
{
    class BaseScreen
    {
        private:
            bool hasBackNav {false};

        public:
            BaseScreen();
            BaseScreen(bool shouldHaveBackNav);
            void DrawBackNav(Screens& currentScreen, Screens targetScreen);
    };
}