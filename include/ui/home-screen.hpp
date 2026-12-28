#pragma once
#include "raylib.h"
#include "base-screen.hpp"
#include "screens.hpp"

namespace UI 
{
    class HomeScreen : public BaseScreen
    {
        private:
            Rectangle sectionBounds;
            void DrawSectionBounds();
            void DrawNavBtn(Screens& currentScreen, Screens targetScreen, const char* btnTxt , float heightOffset);
            void DrawPlayGameBtn(Screens& currentScreen);
            void DrawDecorations();

        public:
            HomeScreen();
            void Draw(Screens& currentScreen);
    };
}