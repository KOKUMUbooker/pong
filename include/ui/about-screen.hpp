#pragma once
#include "base-screen.hpp"
#include "screens.hpp"
#include "raylib.h"

namespace UI 
{
    class AboutScreen : public BaseScreen
    {
        private:
            Rectangle sectionBounds;

        public:
            AboutScreen();
            void Draw(Screens& currentScreen);
    };
}