#pragma once
#include "component.hpp"
#include "baertgame/common.hpp"
#include "baertgame/dev/engine_loggers.hpp"
#include "baertgame/gameplay/network/i_replicated_component.hpp"
#include "boost/container/detail/block_list.hpp"

#include <sys/syslog.h>

namespace baert
{

enum class NetRole
{
    Authority,
    Proxy,
    Predicted
};

class Entity
{
    boost::unordered_flat_map<type_index, unique_ptr<Component>> components; // no map for replicated types so cache behaviour is better
    bool replicates = false;
public:
    uint32 net_id = 0;
    NetRole role;

    template <class T> T *Get();
    IReplicatedComponent* FindReplicated(uint32 id);
    template <class T, class... Args> T *Emplace(Args &&...args);
    template <class T> T* Add(unique_ptr<T>&& component);

    template<class T = Component, class Fn> void ForEach(Fn &&fn);

    bool Replicates() const;
    bool HasAuthority() const;

    void BeginPlay();
    void Tick(float delta);
    void EndPlay();
};

template <class T> T *Entity::Get()
{
    if (auto it = components.find(typeid(T)); it != components.end())
    {
        return dynamic_cast<T *>(it->second.get()); // never null
    }
    return nullptr;
}
template <class T, class... Args> T *Entity::Emplace(Args &&...args)
{
    static_assert(is_base_of_v<Component, T>, "T must be a component");

    if constexpr (is_base_of_v<IReplicatedComponent, T>)
        replicates = true;

    if (components.contains(typeid(T)))
    {
        LOG_ERROR(gameplay_logger, "Tried to emplace a {} component to an entity which already had one", typeid(T).name());
        return nullptr;
    }

    components[typeid(T)] = make_unique<T>(forward<Args>(args)...);
    components[typeid(T)]->owner = this;
    components[typeid(T)]->BeginPlay();

    return components.find(typeid(T))->second.get();
}
template <class T> T *Entity::Add(unique_ptr<T> &&component)
{
    if constexpr (is_base_of_v<IReplicatedComponent, T>)
        replicates = true;
    if (components.contains(typeid(T)))
    {
        LOG_ERROR(gameplay_logger, "Tried to add a {} component to an entity which already had one", typeid(T).name());
        return nullptr;
    }
    components[typeid(T)] = std::move(component);
}
template <class T, class Fn> void Entity::ForEach(Fn &&fn)
{
    for (auto& [_, component] : components)
        if (auto p = dynamic_cast<T *>(component.get()))
            fn(*p);
}
} // namespace baert
