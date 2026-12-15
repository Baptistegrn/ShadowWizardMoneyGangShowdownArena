#include "hitbox.hpp"

#include "collision_matrix.hpp"
#include "hlsl++.h"
#include "collision_matrix.hpp"
namespace baert {

using namespace hlslpp;

bool Hitbox::circle_rect(float2 circleCenter, float radius, float2 rectCenter, float2 half)
{
    float2 closest = clamp(circleCenter, rectCenter - half, rectCenter + half);
    float2 v = circleCenter - closest;
    return all(dot(v, v) <= float1(radius * radius));
}

bool Hitbox::collide_with(Hitbox* other,CollisionMatrix* matrix) const
{
            if (!matrix->interact_with(layer, other -> layer)) return false;

            float2 d = other->center() - center();

            if(shape == Shape::Rect and other -> shape == Shape::Rect)
            {
                return all(abs(d) <= half + other->half);
            }

            if (shape == Shape::Circle and other->shape == Shape::Circle)
            {
                float r = radius + other->radius;
                return all(dot(d, d) <= float1(r * r));
            }

            if (shape == Shape::Rect and other->shape == Shape::Circle)
                return circle_rect(other->center(), other->radius, center(), half);

            if (shape == Shape::Circle and other->shape == Shape::Rect)
                return circle_rect(center(), radius, other->center(), other->half);

            return false;
    };

    std::vector<int2> Hitbox::FutureCells(const float2& future_position) const
    {
        std::vector<int2> new_cells;
        float2 mn, mx;
        if (shape == Shape::Rect)
        {
            mn = future_position-half;
            mx = future_position+half;
        }
        if (shape == Shape::Circle)
        {
            mn = future_position - float2(radius, radius);
            mx = future_position + float2(radius, radius);
        }
        int2 lo = int2(floor(mn));
        if (lo.x < 0) lo.x = 0;
        if (lo.y > 0) lo.y = 0;
        int2 hi = int2(floor(mx));

        for (int i = lo.x; i <= hi.x; i++)
        {
            for (int j = lo.y; j <= hi.y; j++)
            {
                new_cells.emplace_back(i,j);
            }
        }
        return new_cells;

    }
}