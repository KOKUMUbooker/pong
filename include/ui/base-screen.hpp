#pragma once
#include "screens.hpp"

namespace UI 
{
    class BaseScreen
    {
        protected:
            bool hasBackNav {false};

        public:
            BaseScreen();
            BaseScreen(bool shouldHaveBackNav);
            void DrawBackNav(Screens& currentScreen, Screens targetScreen);
    };
}