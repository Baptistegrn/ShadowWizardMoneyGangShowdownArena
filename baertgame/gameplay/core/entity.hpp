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
    bool begun = false;
    bool ended = false;
public:
    uint32 net_id = 0;
    NetRole role = NetRole::Authority;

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

    return Add(make_unique<T>(forward<Args>(args)...));
}
template <class T> T *Entity::Add(unique_ptr<T> &&component)
{
    static_assert(is_base_of_v<Component, T>, "T must be a component");
    if (!component)
        return nullptr;
    if (ended)
        return nullptr;

    auto *result = component.get();
    const auto type = type_index(typeid(*component));
    if (components.contains(type))
    {
        LOG_ERROR(gameplay_logger, "Tried to add a {} component to an entity which already had one", typeid(*component).name());
        return nullptr;
    }

    component->owner = this;
    if (dynamic_cast<IReplicatedComponent *>(result))
        replicates = true;

    components.emplace(type, std::move(component));
    if (begun)
        result->BeginPlay();
    return result;
}
template <class T, class Fn> void Entity::ForEach(Fn &&fn)
{
    for (auto &component : components | views::values)
        if (auto p = dynamic_cast<T *>(component.get()))
            fn(*p);
}
} // namespace baert
