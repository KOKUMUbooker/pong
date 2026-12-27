#pragma once
#include "ball.hpp"
#include "base-screen.hpp"
#include "constants.hpp"
#include "player.hpp"
#include "screens.hpp"
#include "game-settings.hpp"

namespace UI 
{

    struct BaseBallSpeed
    {
        bool hasBeenSet {false};
        float value { Constants::ballSpeed };
    };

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
            BaseBallSpeed baseBallSpeed {}; // Will hold the game speed when the game screen first appears
            // Helps to tell whether the round was recently won otherwise will hold WhichPlayer::None
            Entities::WhichPlayer roundWinner { Entities::WhichPlayer::None }; 
            float roundPauseTimer = 0.0f;
            float roundPauseDuration = 3.0f;

            // utils
            void DrawScreenSeparator();

        public:
            GameScreen();
            void ResetGame(Gameplay::Settings& gameSettings);
            void DrawScoreSection();
            void HandleScoring(float gameSettingBallSpeed);
            void HandleGameOver(Screens& currentScreen, Gameplay::Settings& gameSettings);
            void DrawPauseMenu(Screens& currentScreen, Gameplay::Settings& gameSettings);
            void DrawRoundPauseMenu(Screens& currentScreen, Gameplay::Settings& gameSettings);
            void ChangeBallSpeedAfterRound(Gameplay::Settings& gameSettings, bool isGameOver);
            void Draw(Screens& currentScreen, Gameplay::Settings& gameSettings);
            void ResetRound(Gameplay::Settings& gameSettings);
    };
}
