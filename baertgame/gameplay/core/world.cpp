#include "world.hpp"

#include "baertgame/network/serialization/serialize.hpp"
#include "boost/unordered/unordered_flat_set.hpp"

namespace baert
{
World::World(uint32 seed) : rng(seed)
{
}
void World::Tick(const TickInput &input)
{
}
Entity *World::Create()
{
    // todo
}
Entity *World::GetOrCreateByNetId(uint32 id)
{
    auto it = by_id.find(id);
    if (it != by_id.end())
        return it->second;

    auto entity = make_unique<Entity>();
    entity->net_id = id;
    by_id[id] = entity.get();
    entities.push_back(std::move(entity));

    return by_id[id];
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
            auto n = uint8(0);
            e->ForEach<IReplicatedComponent>([&n](const auto& r) {
                n++;
            });
            Serialize(writer, id);
            Serialize(writer, n);

            e->ForEach<IReplicatedComponent>([&](const IReplicatedComponent& r) {
                auto scratch = Writer();
                r.WriteState(scratch);

                auto type = r.NetTypeId();
                auto len = uint16(scratch.buf.size());
                Serialize(writer, type);
                Serialize(writer, len);
                writer.buf.append_range(scratch.buf);
            });
        }
    }
}
void World::ApplySnapshotBody(Reader &reader, const ReplicationRegistry &registry)
{
    auto count = uint32(0);
    Serialize(reader, count);
    auto seen = boost::unordered_flat_set<uint32>(); // hashset for entities not in snapshot so we can delete them

    for (uint32 i = 0; i < count; i++)
    {
        auto id = uint32(0);
        Serialize(reader, id);
        auto n = uint8(0);
        Serialize(reader, n);
        seen.insert(id);
        auto entity = GetOrCreateByNetId(id);

        for (uint8 j = 0; j < n; j++)
        {
            auto type = uint32(0);
            auto len = uint16(0);
            Serialize(reader, type);
            Serialize(reader, len);
            auto sub = Reader(reader.data.subspan(len));
            auto* comp = entity->FindReplicated(type);
            if (!comp)
            {
                auto fresh = registry.Create(type);
                if (!fresh)
                    continue;
                comp = entity->Add(std::move(fresh));
            }
            comp->ReadState(sub);
        }
    }
    DeleteEntitiesNotIn(seen);
}
void World::DeleteEntitiesNotIn(const boost::unordered_flat_set<uint32> &id_set)
{
    // TODO
}
} // namespace baert