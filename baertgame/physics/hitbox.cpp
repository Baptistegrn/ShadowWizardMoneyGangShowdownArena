#include "hitbox.hpp"

#include "collision_matrix.hpp"
#include "hlsl++.h"
#include "collision_matrix.hpp"
namespace baert
{

using namespace hlslpp;

bool Hitbox::CircleRect(float2 circleCenter, float radius, float2 rectCenter, float2 half)
{
    float2 closest = clamp(circleCenter, rectCenter - half, rectCenter + half);
    float2 v = circleCenter - closest;
    return all(dot(v, v) <= float1(radius * radius));
}

float2 Hitbox::GetPosition()
{
    return position;
}
float2 Hitbox::center() const
{
    return position + offsets;
}
Hitbox *Hitbox::CollideWith(Hitbox *other, CollisionMatrix *matrix) const
{
    return CollideAt(position, other, matrix);
}
Hitbox *Hitbox::CollideAt(const float2 &pos, Hitbox *other, CollisionMatrix *matrix) const
{
    if (!matrix->interact_with(layer, other->layer))
        return nullptr;

    const float2 my_center = pos + offsets;
    float2 d = other->center() - my_center;

    if (shape == Shape::Rect and other->shape == Shape::Rect)
    {
        if (all(abs(d) <= half + other->half))
            return other;
        return nullptr;
    }

    if (shape == Shape::Circle and other->shape == Shape::Circle)
    {
        float r = radius + other->radius;
        if (all(dot(d, d) <= float1(r * r)))
            return other;
        return nullptr;
    }

    if (shape == Shape::Rect and other->shape == Shape::Circle)
    {
        if (CircleRect(other->center(), other->radius, my_center, half))
            return other;
        return nullptr;
    }
    if (shape == Shape::Circle and other->shape == Shape::Rect)
    {
        if (CircleRect(center(), radius, other->center(), other->half))
            return other;
        return nullptr;
    }
    return nullptr;
};

std::vector<int2> Hitbox::FutureCells(const float2 &future_position) const
{
    std::vector<int2> new_cells;
    float2 mn, mx;
    if (shape == Shape::Rect)
    {
        mn = future_position - half;
        mx = future_position + half;
    }
    if (shape == Shape::Circle)
    {
        mn = future_position - float2(radius, radius);
        mx = future_position + float2(radius, radius);
    }
    int2 lo = int2(floor(mn));
    if (lo.x < 0)
        lo.x = 0;
    if (lo.y < 0)
        lo.y = 0;
    int2 hi = int2(floor(mx));

    for (int i = lo.x; i <= hi.x; i++)
    {
        for (int j = lo.y; j <= hi.y; j++)
        {
            new_cells.emplace_back(i, j);
        }
    }
    return new_cells;
}
void Hitbox::UpdateCells(vector<int2> future_cells)
{
    cells = future_cells;
}

Hitbox Hitbox::CreateRect(float2 pos, float2 half_size)
{
    Hitbox h;
    h.shape = Shape::Rect;
    h.position = pos;
    h.offsets = float2(0.f, 0.f);
    h.half = half_size;
    return h;
}
Hitbox Hitbox::CreateCircle(float2 pos, float r)
{
    Hitbox h;
    h.shape = Shape::Circle;
    h.position = pos;
    h.offsets = float2(0.f, 0.f);
    h.radius = r;
    return h;
}
} // namespace baert