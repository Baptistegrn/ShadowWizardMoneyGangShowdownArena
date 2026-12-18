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
bool World::WriteSnapshot(Writer &writer)
{
    auto snapshot = Writer();
    if (!WriteSnapshotBody(snapshot))
        return false;

    writer.buf.insert(writer.buf.end(), snapshot.buf.begin(), snapshot.buf.end());
    return true;
}
void World::ApplySnapshot(Reader &reader, const ReplicationRegistry &registry)
{
    ApplySnapshotBody(reader, registry);
}
bool World::WriteSnapshotBody(Writer &writer)
{
    auto count = uintsize(0);
    for (const auto & entity : entities)
        if (entity->Replicates())
            count++;
    if (count > UINT32_MAX)
        return false;
    auto entityCount = uint32(count);
    Serialize(writer, entityCount);

    for (const auto& e : entities)
    {
        if (e->Replicates())
        {
            auto id = e->net_id;
            auto componentCount = uintsize(0);
            e->ForEach<IReplicatedComponent>([&componentCount](const auto& r) {
                componentCount++;
            });
            if (componentCount > UINT8_MAX)
                return false;
            auto n = uint8(componentCount);
            Serialize(writer, id);
            Serialize(writer, n);

            auto componentsValid = true;
            e->ForEach<IReplicatedComponent>([&](const IReplicatedComponent& r) {
                auto scratch = Writer();
                r.WriteState(scratch);
                if (scratch.buf.size() > UINT16_MAX)
                {
                    componentsValid = false;
                    return;
                }

                auto type = r.NetTypeId();
                auto len = uint16(scratch.buf.size());
                Serialize(writer, type);
                Serialize(writer, len);
                writer.buf.append_range(scratch.buf);
            });
            if (!componentsValid)
                return false;
        }
    }
    return true;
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