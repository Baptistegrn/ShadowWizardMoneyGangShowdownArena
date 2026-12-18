#pragma once
#include "i_replicated_component.hpp"
#include "baertgame/dev/engine_loggers.hpp"

namespace baert
{

class ReplicationRegistry
{
    using Factory = unique_ptr<IReplicatedComponent> (*)();
    boost::unordered_flat_map<uint32, Factory> factories;

  public:
    template <typename T> void Register();
    unique_ptr<IReplicatedComponent> Create(uint32 id) const;
};

template <typename T> void ReplicationRegistry::Register()
{
    if (factories.contains(T::kNetTypeId))
    {
        LOG_ERROR(network_logger,
                  "The ID ({}) of {} was already registered, we won't override what was already present", T::kNetTypeId,
                  typeid(T).name());
        return;
    }
    factories[T::kNetTypeId] = [] -> unique_ptr<IReplicatedComponent> { return make_unique<T>(); };
}
} // namespace baert
