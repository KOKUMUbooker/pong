#pragma once

#include "raylib.h"
namespace Constants {
    const int screenWidth = 800;
    const int screenHeight = 720;
    // Screen dimensions for where the actual gameplay runs 
    const int GameScreenWidth = 800;
    const int GameScreenHeight = 600;
    const int MaxGameRounds = 5;
    
    const float playerEdgeOffset = 5.0f;
    const float playerWidth = 50.0f;
    const float playerSpeed = 400.0f;
    const float playerHeight = GameScreenHeight / 3.0f;
    const float playerYStartPoint = GameScreenHeight / 3.0f;

    const float ballRadius = 15.0f;
    const float maxBallSpeed = 1500.0f;
    const float ballSpeed = 650.0f;
    const float maxBounceAngle = 60.0f;
    const Vector2 defaultBallPos = {
        // add minus 8 to ensure ball always collides with player 2 , make player 1 always start with a handicap
        playerEdgeOffset + playerWidth + ballRadius - 8,
        GameScreenHeight / 2.0f
    };

    const float UIBtnHeight { 48.0f };
    const float UIBtnWidth { 64.0f };
}