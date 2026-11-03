#pragma once
#include "../LightEngine/Entity.h"

class DummyEntity : public Entity
{
public:
    void OnCollision(Entity* other) override;
};
