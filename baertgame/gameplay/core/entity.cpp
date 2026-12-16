#include "entity.hpp"

namespace baert
{

NetRole Entity::GetRole() const
{
    return role;
}
bool Entity::HasAuthority() const
{
    return GetRole() == NetRole::Authority;
}
uint32 Entity::GetNetId() const
{
    return net_id;
}
void Entity::BeginPlay()
{
    for (const auto &component : components)
        component.second->BeginPlay();
}
void Entity::Tick(float delta)
{
    for (const auto &component : components)
        component.second->Tick(delta);
}
void Entity::EndPlay()
{
    for (const auto &component : components)
        component.second->EndPlay();
}
} // namespace baert