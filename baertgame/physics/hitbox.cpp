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
}