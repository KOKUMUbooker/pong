#include "player.hpp"
#include "game-settings.hpp"

namespace Gameplay 
{
    Settings::Settings() 
    {}

    bool Settings::get2PlayerModeEnabled()
    {
        return this->twoPlayerModeEnabled;
    }

    void Settings::set2PlayerModeEnabled(bool enabled)
    {
        this->twoPlayerModeEnabled = enabled;
    }

    float Settings::getBallSpeed()
    {
        return this->ballSpeed;
    }

    void Settings::setBallSpeed(float speed)
    {
        this->ballSpeed = speed;
    }

    float Settings::getPlayerSpeed(Entities::WhichPlayer player)
    {
        if (player == Entities::WhichPlayer::One)
            return this->player1Speed;
        else if (player == Entities::WhichPlayer::Two)
            return this->player2Speed;
        else
            return 0.0f;
    }

    void Settings::setPlayerSpeed(Entities::WhichPlayer player, float speed)
    {
        if (player == Entities::WhichPlayer::One)
            this->player1Speed = speed;
        else if (player == Entities::WhichPlayer::Two)
           this->player2Speed = speed;
    }

    void Settings::ResetSettings()
    {
        twoPlayerModeEnabled = false;
        ballSpeed = Constants::ballSpeed;
        player1Speed = Constants::playerSpeed;
        player2Speed = Constants::playerSpeed;
    }
}