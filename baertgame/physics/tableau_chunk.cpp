#include "hlsl++.h"
#include "tableau_chunk.hpp"

namespace baert
{

void TableauChunk::RemoveData(Hitbox *hb)
{
    for (const int2 &c : hb->cells)
    {
        auto &cell = data[c.x + c.y * width];
        cell.erase(std::remove(cell.begin(), cell.end(), hb), cell.end());
    }
}

void TableauChunk::UpdateCells(Hitbox *hb)
{
    RemoveData(hb);
    vector<int2> where_to_put = hb->FutureCells(hb->GetPosition());
    for (const int2 &c : where_to_put)
    {
        AddData(c.x, c.y, hb);
    }
    hb->UpdateCells(where_to_put);
}

vector<Hitbox*> TableauChunk::FutureCollisions(Hitbox* hb,float2 future_position)
{
    vector<int2> cells_to_check = hb->FutureCells(future_position);
    vector<Hitbox*> collisions;
    for (const int2 &cell : cells_to_check)
    {
        vector<Hitbox*>hitboxes_in_cell = GetData(cell.x,cell.y);
        for (Hitbox* other : hitboxes_in_cell)
        {
            if (cell.x >= width || cell.y >= height) continue;
            if (other!=hb)
            {
                if (std::find(collisions.begin(), collisions.end(), other) == collisions.end() && hb->CollideAt(future_position, other, &collision_matrix))
                {
                    collisions.push_back(other);
                }
            }
        }
    }
    return collisions;
}

}