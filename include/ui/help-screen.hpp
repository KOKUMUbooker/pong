#include "base-screen.hpp"
#include "screens.hpp"

namespace UI 
{
    class HelpScreen : public BaseScreen
    {
        private:
            

        public:
            HelpScreen();
            void Draw(Screens& currentScreen);
    };
}