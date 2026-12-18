#pragma once
#include "entity.hpp"
#include "tick_input.hpp"
#include "baertgame/common.hpp"
#include "baertgame/gameplay/network/replication_registry.hpp"
#include "baertgame/network/serialization/reader.hpp"
#include "baertgame/network/serialization/writer.hpp"
#include "boost/unordered/unordered_flat_set.hpp"

#include <random>
#include <span>

namespace baert
{
class World
{
  public:
    static constexpr auto kSimulationFps = 60.0f;
    static constexpr auto kStep = 1.0f / kSimulationFps;

  private:
    vector<unique_ptr<Entity>> entities;
    boost::unordered_flat_map<uint32, Entity *> by_id;
    uint32 next_net_id = 1;
    mt19937 rng;

  public:
    explicit World(uint32 seed);

    void Tick(const TickInput &input);

    Entity* Create();
    Entity* GetOrCreateByNetId(uint32 id);
    bool WriteSnapshot(Writer& writer);
    void ApplySnapshot(Reader& reader, const ReplicationRegistry& registry);

    template <typename Fn> void ForEachEntity(Fn&& fn);

private:
    bool WriteSnapshotBody(Writer& writer);
    void ApplySnapshotBody(Reader& reader, const ReplicationRegistry& registry);
    void DeleteEntitiesNotIn(const boost::unordered_flat_set<uint32>& id_set);
};

template <typename Fn> void World::ForEachEntity(Fn &&fn)
{
    for (auto &entity : entities)
        fn(*entity);
}

} // namespace baert
