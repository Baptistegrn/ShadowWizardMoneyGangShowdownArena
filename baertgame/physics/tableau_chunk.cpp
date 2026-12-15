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
    AddData(hb);
}

}