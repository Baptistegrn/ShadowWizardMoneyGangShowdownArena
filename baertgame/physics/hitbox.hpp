#pragma once
#include "collision_matrix.hpp"
#include "hlsl++.h"
namespace baert
{
enum class Layer : uint8_t;
enum class Shape { Rect, Circle };

using namespace hlslpp;



class Hitbox
{
private:
    Shape shape = Shape::Rect;
    float2 position;
    float2 offsets;
    float2 half; //for rectangles, x = width and y = height
    float radius = 0; // for circles

public:
    Layer layer = Layer::Players;
    float2 center() const { return position + offsets; };
    bool collide_with(Hitbox* other,CollisionMatrix* matrix) const;
    static bool circle_rect(float2 circleCenter, float radius, float2 rectCenter, float2 half);

    };
}
