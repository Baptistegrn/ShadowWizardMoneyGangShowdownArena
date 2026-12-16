#include "collision_matrix.hpp"
#include <array>

namespace baert
//   0 1 2 3
// 0  x v v x  WALLS
// 1  v v v v  PLAYERS
// 2  v v v x  SPELLS
// 3  x v x x  VIDE
// v = interact, x = doesn't interact
{

CollisionMatrix::CollisionMatrix()
{
    enable(Layer::Players, Layer::Walls);
    enable(Layer::Players, Layer::Void);
    enable(Layer::Players, Layer::Spells);
    enable(Layer::Players, Layer::Players);
    enable(Layer::Spells, Layer::Walls);
    enable(Layer::Spells, Layer::Spells);
}
void CollisionMatrix::enable(Layer a, Layer b)
{
    // enable interactions between layer a and b
    masks[size_t(a)] |= 1u << size_t(b);
    masks[size_t(b)] |= 1u << size_t(a);
}

bool CollisionMatrix::interact_with(Layer a, Layer b) const
{
    return masks[size_t(a)] & (1u << size_t(b));
}
};
