#pragma once
#include "baertgame/common.hpp"

namespace baert
{
class Entity;

struct Component
{
    Entity *owner = nullptr;
    virtual ~Component() = default;

    virtual void BeginPlay();
    virtual void Tick(float delta);
    virtual void EndPlay();
};

} // namespace baert
