#pragma once
#include "base-screen.hpp"
#include "screens.hpp"
#include "raylib.h"

namespace UI 
{
    struct DevDetails
    {
        const char* devSite;
        const char* devGitHub;
        const char* sourceCode;
    };

    class AboutScreen : public BaseScreen
    {
        private:
            Rectangle sectionBounds;
            void DrawDivider(float leftOffset, float YOffset);
            void DrawTechPills(float width ,float XOffset, float itemGap, const char* text);
            bool DrawDevActions(float width ,float XOffset, float itemGap, const char* text);
            DevDetails devDetails { "https://bkokumu.com", "https://github.com/KOKUMUbooker", "https://github.com/KOKUMUbooker/pong" };
        
        public:
            AboutScreen();
            void Draw(Screens& currentScreen);
    };
}