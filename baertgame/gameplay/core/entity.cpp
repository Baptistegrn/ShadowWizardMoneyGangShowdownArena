#include "entity.hpp"

#include "baertgame/gameplay/network/i_replicated_component.hpp"

namespace baert
{
IReplicatedComponent *Entity::FindReplicated(uint32 id)
{
    IReplicatedComponent* component = nullptr;
    ForEach<IReplicatedComponent>([&](IReplicatedComponent& c) {
        if (c.NetTypeId() == id)
            component = &c;
    });
    return component;
}
bool Entity::Replicates() const
{
    return replicates;
}
bool Entity::HasAuthority() const
{
    return role == NetRole::Authority;
}
void Entity::BeginPlay()
{
    if (begun || ended)
        return;

    begun = true;
    for (const auto &component : components)
        component.second->BeginPlay();
}
void Entity::Tick(float delta)
{
    if (!begun || ended)
        return;

    for (const auto &component : components)
        component.second->Tick(delta);
}
void Entity::EndPlay()
{
    if (ended)
        return;

    ended = true;
    if (!begun)
        return;

    for (const auto &component : components)
        component.second->EndPlay();
}
} // namespace baert