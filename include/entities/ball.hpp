#pragma once
#include "entity.hpp"

namespace Entities 
{
    class Ball : public Entity
    {
        private:
            float ballRadius;

        public:
            Ball();
            Ball(float Radius);
            void Draw();
    };
}