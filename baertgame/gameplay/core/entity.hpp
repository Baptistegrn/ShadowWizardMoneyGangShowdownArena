#pragma once
#include "component.hpp"
#include "baertgame/common.hpp"
#include "baertgame/dev/engine_loggers.hpp"

#include <sys/syslog.h>

namespace baert
{

enum class NetRole
{
    Authority,
    Proxy,
    Predicted
};

class Entity final
{
    uint32 net_id = 0;
    NetRole role;
    boost::unordered_flat_map<type_index, unique_ptr<Component>> components;
public:
    template <class T> T* Get();
    template <class T, class... Args> T *Add(Args &&...args);

    NetRole GetRole() const;
    bool HasAuthority() const;
    uint32 GetNetId() const;

    void BeginPlay();
    void Tick(float delta);
    void EndPlay();
};

template <class T> T *Entity::Get()
{
    if (auto it = components.find(typeid(T));
        it != components.end())
    {
        return dynamic_cast<T*>(it->second.get()); // never null
    }
    return nullptr;
}
template <class T, class... Args> T* Entity::Add(Args &&...args)
{
    static_assert(is_base_of_v<Component, T>, "T must be a component");

    if (components.contains(typeid(T)))
    {
        LOG_ERROR(gameplay_logger, "Tried to add a {} component to an entity which already had one", typeid(T).name());
        return nullptr;
    }

    components[typeid(T)] = make_unique<T>(forward<Args>(args)...);
    components[typeid(T)]->owner = this;
    components[typeid(T)]->BeginPlay();

    return components.find(typeid(T))->second.get();
}
} // namespace baert

