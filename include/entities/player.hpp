#pragma once
#include "entity.hpp"

namespace Entities 
{
    class Player: public Entity
    {
        private:
            bool isMainPlayer {false};

        public:
            Player();
            Player(bool isMainPlayer);
            void Draw();
            void HandleInput();
    };
}