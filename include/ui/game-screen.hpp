#include "ball.hpp"
#include "base-screen.hpp"
#include "player.hpp"
#include "screens.hpp"
#include "game-settings.hpp"

namespace UI 
{
    class GameScreen : public BaseScreen
    {
        private:
            // Game entities
            Entities::Player player1 {true};
            Entities::Player player2 {false};
            Entities::Ball ball {};

            // Game state
            bool gameOver {false};
            bool gamePaused {false};

            // utils
            bool CheckGameOver();
            void DrawScreenSeparator();

        public:
            GameScreen();
            void ResetGame(float gameSettingBallSpeed);
            void DrawScoreSection();
            void HandleGameOver(Screens& currentScreen, float gameSettingBallSpeed);
            void DrawPauseMenu(Screens& currentScreen, Gameplay::Settings& gameSettings);
            void Draw(Screens& currentScreen, Gameplay::Settings& gameSettings);
    };
}
