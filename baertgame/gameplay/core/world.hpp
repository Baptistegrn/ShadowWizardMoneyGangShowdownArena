#pragma once
#include "../tick_input.hpp"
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
    mt19937 rng;

  public:
    explicit World(uint32 seed);

    void Tick(const TickInput &input);
};

} // namespace baert
