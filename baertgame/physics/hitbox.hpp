#pragma once
#include "collision_matrix.hpp"
#include "hlsl++.h"
#include "baertgame/common.hpp"
#include <utility>
#include <vector>
namespace baert
{
enum class Layer : uint8_t;
enum class Shape
{
    Rect,
    Circle,
    Poly5
};

using namespace hlslpp;
struct GameObject; // todo
class Hitbox
{
  private:
    Shape shape = Shape::Rect;
    float2 position;
    float2 offsets;
    float2 half;      // for rectangles, x = width and y = height
    float radius = 0; // for circles
    GameObject *entity;

  public:
    static Hitbox CreateRect(float2 pos, float2 half_size);
    static Hitbox CreateCircle(float2 pos, float r);
    vector<int2> cells;
    Layer layer = Layer::Players;
    float2 GetPosition()
    {
        return position;
    }
    float2 center() const
    {
        return position + offsets;
    }
    Hitbox *CollideWith(Hitbox *other, CollisionMatrix *matrix) const
    {
        return CollideAt(position, other, matrix);
    }
    Hitbox *CollideAt(const float2 &pos, Hitbox *other, CollisionMatrix *matrix) const;
    static bool CircleRect(float2 circleCenter, float radius, float2 rectCenter, float2 half);
    vector<int2> FutureCells(const float2 &future_position) const;
    void UpdateCells(vector<int2> future_cells)
    {
        cells = future_cells;
    }
};
} // namespace baert
