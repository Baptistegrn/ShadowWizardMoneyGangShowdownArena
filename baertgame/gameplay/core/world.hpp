#pragma once
#include "entity.hpp"
#include "tick_input.hpp"
#include "baertgame/common.hpp"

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
};

} // namespace baert
