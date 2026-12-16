#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace baert
{
enum class Layer : uint8_t
{
    Walls,
    Players,
    Spells,
    Void,
    Count
};

constexpr std::size_t NbLayers = static_cast<std::size_t>(Layer::Count);

class CollisionMatrix
{
  private:
    std::array<uint32_t, NbLayers> masks{};

  public:
    CollisionMatrix();
    void enable(Layer a, Layer b);
    bool interact_with(Layer a, Layer b) const;
};
} // namespace baert