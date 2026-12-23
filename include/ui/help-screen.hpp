#pragma once
#include "base-screen.hpp"
#include "screens.hpp"
#include "raylib.h"

namespace UI 
{
    class HelpScreen : public BaseScreen
    {
        private:
            Rectangle sectionBounds;
            void DrawDivider(float leftOffset, float YOffset);

        public:
            HelpScreen();
            void Draw(Screens& currentScreen);
    };
}