#pragma once

#include "texture.hpp"

namespace baert
{

class SpriteSheet
{
  public:
    /// Describe a regular grid of same-sized frames in a texture.
    /// margin is the outer padding and spacing is the gap between frames, both in pixels.
    SpriteSheet(const Texture &texture, int frameWidth, int frameHeight, int margin = 0, int spacing = 0);

    /// Return the total number of frames in the grid.
    int GetFrameCount() const;

    /// Get a frame's source rectangle in texture pixels; indices are row-major, starting at zero.
    float4 GetSourceRect(int index) const;

    /// Draw a frame into a destination rectangle on screen.
    void Draw(int index, float4 dst) const;

  private:
    const Texture *texture;
    int frameWidth;
    int frameHeight;
    int margin;
    int spacing;
    int columns;
    int rows;
};

} // namespace baert
