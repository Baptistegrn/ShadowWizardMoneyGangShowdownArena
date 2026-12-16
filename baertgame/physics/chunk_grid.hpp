#pragma once
#include "hitbox.hpp"
#include "hlsl++.h"
#include "baertgame/common.hpp"
#include <vector>

namespace baert
{

struct ChunkGrid
{
    vector<vector<Hitbox *>> data;
    int32 height;
    int32 width;
    CollisionMatrix collision_matrix;
    ChunkGrid(int32 w, int32 h) : data(w * h), height(h), width(w)
    {
    }

    const vector<Hitbox *> &GetData(int32 x, int32 y) const;

    void AddData(int32 x, int32 y, Hitbox *to_add);

    void RemoveData(Hitbox *hb);
    void UpdateCells(Hitbox *hb);
    vector<Hitbox *> FutureCollisions(Hitbox *hb, float2 future_position);
};

} // namespace baert
