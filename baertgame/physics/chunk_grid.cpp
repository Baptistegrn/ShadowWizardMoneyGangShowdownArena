#include "hlsl++.h"
#include "chunk_grid.hpp"

namespace baert
{

const vector<Hitbox *> &ChunkGrid::GetData(int32 x, int32 y) const
{
    return data[x + y * width];
}
void ChunkGrid::AddData(int32 x, int32 y, Hitbox *to_add)
{
    data[x + y * width].push_back(to_add);
}
void ChunkGrid::RemoveData(Hitbox *hb)
{
    for (const int2 &c : hb->cells)
    {
        auto &cell = data[c.x + c.y * width];
        cell.erase(remove(cell.begin(), cell.end(), hb), cell.end());
    }
}

void ChunkGrid::UpdateCells(Hitbox *hb)
{
    RemoveData(hb);
    vector<int2> where_to_put = hb->FutureCells(hb->GetPosition());
    for (const int2 &c : where_to_put)
    {
        AddData(c.x, c.y, hb);
    }
    hb->UpdateCells(where_to_put);
}

vector<Hitbox *> ChunkGrid::FutureCollisions(Hitbox *hb, float2 future_position)
{
    vector<int2> cells_to_check = hb->FutureCells(future_position);
    vector<Hitbox *> collisions;
    for (const int2 &cell : cells_to_check)
    {
        vector<Hitbox *> hitboxes_in_cell = GetData(cell.x, cell.y);
        for (Hitbox *other : hitboxes_in_cell)
        {
            if (cell.x >= width || cell.y >= height)
                continue;
            if (other != hb)
            {
                if (find(collisions.begin(), collisions.end(), other) == collisions.end() &&
                    hb->CollideAt(future_position, other, &collision_matrix))
                {
                    collisions.push_back(other);
                }
            }
        }
    }
    return collisions;
}

} // namespace baert