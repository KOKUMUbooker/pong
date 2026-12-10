#include "entity.hpp"
#include "raylib.h"

namespace Entities 
{
    Entity::Entity()
    {}

    Vector2 Entity::GetPos()
    {
        return this->pos;
    }

    void Entity::SetPos(Vector2 pos)
    {
        this->pos = pos;
    }
}