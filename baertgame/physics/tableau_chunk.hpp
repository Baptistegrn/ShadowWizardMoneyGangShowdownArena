#pragma once
#include "hitbox.hpp"
#include "hlsl++.h"
#include <vector>

namespace baert
{


struct TableauChunk
{
    std::vector<std::vector<Hitbox*>> data;
    int height;
    int width;
    CollisionMatrix collision_matrix;
    TableauChunk(int w, int h) : data(w * h), height(h), width(w) {}

    const std::vector<Hitbox*>& GetData(int x, int y) const
    {
        return data[x + y * width];
    }

    void AddData(int x, int y, Hitbox *to_add)
    {
        data[x+y*width].push_back(to_add);
    }

    void RemoveData(Hitbox *hb);
    void UpdateCells(Hitbox *hb);
    vector<Hitbox*> FutureCollisions(Hitbox *hb,float2 future_position);



};

}
