#pragma once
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
            int gameRound {1};
            // Helps to tell whether the round was recently won otherwise will hold WhichPlayer::None
            Entities::WhichPlayer roundWinner { Entities::WhichPlayer::None }; 
            float roundPauseTimer = 0.0f;
            float roundPauseDuration = 3.0f;

            // utils
            void DrawScreenSeparator();

        public:
            GameScreen();
            void ResetGame(float gameSettingBallSpeed);
            void DrawScoreSection();
            void HandleScoring(float gameSettingBallSpeed);
            void HandleGameOver(Screens& currentScreen, float gameSettingBallSpeed);
            void DrawPauseMenu(Screens& currentScreen, Gameplay::Settings& gameSettings);
            void DrawRoundPauseMenu(Screens& currentScreen, float gameSettingBallSpeed);
            void Draw(Screens& currentScreen, Gameplay::Settings& gameSettings);
            void ResetRound(float gameSettingBallSpeed);
    };
}
