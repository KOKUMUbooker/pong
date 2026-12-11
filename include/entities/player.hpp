#pragma once
#include "entity.hpp"
#include "raylib.h"

namespace Entities 
{
    class Player: public Entity
    {
        private:
            bool isMainPlayer {false};
            Vector2 GetDefaultPlayerPos();

        public:
            Player();
            Player(bool isMainPlayer);
            void Draw();
            void Reset();
            void HandleInput();
            Rectangle GetBounds();
    };
}