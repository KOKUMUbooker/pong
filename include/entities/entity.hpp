#pragma once
#include "raylib.h"

namespace Entities 
{
    class Entity
    {
        protected:
            Vector2 pos;

        public:
            Entity();
            Vector2 GetPos();
            void SetPos(Vector2 pos);
    };
}