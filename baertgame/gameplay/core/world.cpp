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
    while (next_net_id == 0 || by_id.contains(next_net_id))
        next_net_id++;

    auto entity = make_unique<Entity>();
    entity->net_id = next_net_id++;
    auto *result = entity.get();
    by_id.emplace(entity->net_id, result);
    entities.push_back(std::move(entity));
    return result;
}
Entity *World::GetOrCreateByNetId(uint32 id)
{
    auto it = by_id.find(id);
    if (it != by_id.end())
        return it->second;

    auto entity = make_unique<Entity>();
    entity->net_id = id;
    entity->role = NetRole::Proxy;
    auto *result = entity.get();
    by_id.emplace(id, result);
    entities.push_back(std::move(entity));

    return result;
}
void World::WriteSnapshot(Writer &writer)
{
    WriteSnapshotBody(writer);
}
void World::ApplySnapshot(Reader &reader, const ReplicationRegistry &registry)
{
    ApplySnapshotBody(reader, registry);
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
    if (!reader.ok)
        return;

    auto seen = boost::unordered_flat_set<uint32>(); // hashset for entities not in snapshot so we can delete them

    for (uint32 i = 0; i < count; i++)
    {
        auto id = uint32(0);
        Serialize(reader, id);
        if (!reader.ok)
            return;

        auto n = uint8(0);
        Serialize(reader, n);
        if (!reader.ok)
            return;
        if (!seen.insert(id).second)
        {
            reader.ok = false;
            return;
        }

        auto entity = GetOrCreateByNetId(id);

        for (uint8 j = 0; j < n; j++)
        {
            auto type = uint32(0);
            auto len = uint16(0);
            Serialize(reader, type);
            Serialize(reader, len);
            if (!reader.ok)
                return;
            if (reader.position > reader.data.size() || len > reader.data.size() - reader.position)
            {
                reader.ok = false;
                return;
            }

            auto payload = reader.data.subspan(reader.position, len);
            reader.position += len;
            auto sub = Reader{.data = payload};
            auto* comp = entity->FindReplicated(type);
            if (!comp)
            {
                auto fresh = registry.Create(type);
                if (!fresh)
                    continue;

                if (fresh->NetTypeId() != type)
                {
                    reader.ok = false;
                    return;
                }
                fresh->owner = entity;
                fresh->ReadState(sub);
                if (!sub.ok || sub.position != sub.data.size())
                {
                    reader.ok = false;
                    return;
                }
                comp = entity->Add(std::move(fresh));
                if (!comp)
                {
                    reader.ok = false;
                    return;
                }
            }
            else
            {
                comp->ReadState(sub);
                if (!sub.ok || sub.position != sub.data.size())
                {
                    reader.ok = false;
                    return;
                }
            }
        }

        entity->BeginPlay();
    }

    if (reader.ok)
        DeleteEntitiesNotIn(seen);
}
void World::DeleteEntitiesNotIn(const boost::unordered_flat_set<uint32> &id_set)
{
    auto it = entities.begin();
    while (it != entities.end())
    {
        auto &entity = *it;
        if (entity->role == NetRole::Proxy && !id_set.contains(entity->net_id))
        {
            entity->EndPlay();
            by_id.erase(entity->net_id);
            it = entities.erase(it);
        }
        else
            ++it;
    }
}
} // namespace baert