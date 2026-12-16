#pragma once

#include "baertgame/common.hpp"

#include <SDL3/SDL.h>
#include <expected>
#include <filesystem>
#include <hlsl++.h>

namespace baert
{
using namespace hlslpp;
namespace fs = std::filesystem;

class Renderer;

enum class TextureError
{
    LoadFailed,
    QuerySizeFailed // yeah this is possible
};

class Texture
{
  public:
    static std::expected<Texture, TextureError> Create(Renderer &renderer, const fs::path &path);
    ~Texture();

    Texture(const Texture &) = delete;
    Texture &operator=(const Texture &) = delete;

    Texture(Texture &&other) noexcept;
    Texture &operator=(Texture &&other) noexcept;

    // Draw texture at pos (x, y) with original size
    void Draw(float2 pos) const;

    // Draw texture at destination rect (x, y, width, height)
    void Draw(float4 rect) const;

    // Draw a source region in texture pixels to a destination rect on screen
    void DrawRegion(float4 src, float4 dst) const;

    void SetAlpha(uint8 alpha);
    float2 GetSize() const;

  private:
    Texture(Renderer *renderer, SDL_Texture *tex, float2 size);

    Renderer *renderer = nullptr;
    SDL_Texture *tex = nullptr;
    float2 size = float2(0.0f, 0.0f);
};
} // namespace baert
