#include "replication_registry.hpp"

namespace baert
{
unique_ptr<IReplicatedComponent> ReplicationRegistry::Create(uint32 id) const
{
    auto it = factories.find(id);
    if (it == factories.end())
    {
        LOG_ERROR(network_logger, "Tried to create a component but id is unknown");
        return nullptr;
    }
    return it->second();
}
} // baert