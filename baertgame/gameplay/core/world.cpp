#include "world.hpp"

#include "baertgame/network/serialization/serialize.hpp"

namespace baert
{
World::World(uint32 seed)
{
}
void World::Tick(const TickInput &input)
{
}
void World::WriteSnapshotBody(Writer &writer)
{
    auto count = uint32(0);
    for (const auto & entity : entities)
        if (entity->Replicates())
            count++;
    Serialize(writer, count);

    for (const auto& e : entities)
    {
        if (e->Replicates())
        {
            auto id = e->net_id;
            auto n = uint8(e.re)
        }
    }
}
void World::ApplySnapshotBody(Reader &reader, const ReplicationRegistry &registry)
{
}
} // namespace baert