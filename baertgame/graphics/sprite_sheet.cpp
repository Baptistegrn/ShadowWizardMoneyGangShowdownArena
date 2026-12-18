#include "sprite_sheet.hpp"

#include <stdexcept>

namespace baert
{

SpriteSheet::SpriteSheet(const Texture &texture, int frameWidth, int frameHeight, int margin, int spacing)
    : texture(&texture), frameWidth(frameWidth), frameHeight(frameHeight), margin(margin), spacing(spacing), columns(0),
      rows(0)
{
    if (frameWidth <= 0 || frameHeight <= 0 || margin < 0 || spacing < 0)
        throw std::invalid_argument(
            "Sprite sheet dimensions, margin, and spacing must be non-negative; frame dimensions must be positive");

    const int availableWidth = static_cast<int>(texture.GetWidth()) - 2 * margin;
    const int availableHeight = static_cast<int>(texture.GetHeight()) - 2 * margin;
    const int columnStep = frameWidth + spacing;
    const int rowStep = frameHeight + spacing;

    if (availableWidth < frameWidth || availableHeight < frameHeight || (availableWidth + spacing) % columnStep != 0 ||
        (availableHeight + spacing) % rowStep != 0)
        throw std::invalid_argument("Texture dimensions do not match the sprite sheet layout");

    columns = (availableWidth + spacing) / columnStep;
    rows = (availableHeight + spacing) / rowStep;
}

int SpriteSheet::GetFrameCount() const
{
    return columns * rows;
}

float4 SpriteSheet::GetSourceRect(int index) const
{
    if (index < 0 || index >= GetFrameCount())
        throw std::out_of_range("Sprite sheet frame index is out of range");

    const int column = index % columns;
    const int row = index / columns;
    return float4(static_cast<float>(margin + column * (frameWidth + spacing)),
                  static_cast<float>(margin + row * (frameHeight + spacing)), static_cast<float>(frameWidth),
                  static_cast<float>(frameHeight));
}

void SpriteSheet::Draw(int index, float4 dst) const
{
    texture->DrawRegion(GetSourceRect(index), dst);
}

} // namespace baert
