#include "base-screen.hpp"
#include "screens.hpp"

namespace UI 
{
    class SettingsScreen : public BaseScreen
    {
        private:
            

        public:
            SettingsScreen();
            void Draw(Screens& currentScreen);
    };
}