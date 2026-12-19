#pragma once
#include "ball.hpp"
#include "player.hpp"
#include "screens.hpp"

namespace Utils 
{
    void PrintPlayerHitpoint(Entities::PlayerHitPoint hitPoint);
    bool CheckGameOver(float ballXPos, float ballRadius);
    void DrawGameScreenDivider();
    void DrawBottomGameSection(int Player1Score, int player2Score);
    void RestartGame(bool& gameOver, Entities::Player& player1, Entities::Player& player2, Entities::Ball& ball);
    void HandleGameover(UI::Screens& currentScreen ,bool& gameOver,Entities::Player& player1, Entities::Player& player2, Entities::Ball& ball);
    void GoToHomeScreen(UI::Screens& data);
}