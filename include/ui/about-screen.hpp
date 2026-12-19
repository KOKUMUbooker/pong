#include "base-screen.hpp"
#include "screens.hpp"

namespace UI 
{
    class AboutScreen : public BaseScreen
    {
        private:
            

        public:
            AboutScreen();
            void Draw(Screens& currentScreen);
    };
}