#pragma once

#include "assets_manager.hpp"
#include "baertgame/platform/window.hpp"

#include <hlsl++.h>
#include <string_view>

namespace baert
{
using namespace hlslpp;

class Renderer
{
    SDL_Renderer *renderer = nullptr;
    AssetManager asset_manager;

  public:
    Renderer(const Window &window);
    ~Renderer();

    Renderer(const Renderer &) = delete;
    Renderer &operator=(const Renderer &) = delete;

    // Clear the current render target before drawing a frame
    void Clear() const;

    // Present the completed frame to the window
    void Present() const;

    // Draw textures
    void Draw(std::string_view name, float2 pos) const;
    void Draw(std::string_view name, float4 rect) const;
    void DrawRegion(std::string_view name, float4 src, float4 dst) const;

    AssetManager &GetAssetManager();
    [[nodiscard]] const AssetManager &GetAssetManager() const;
    [[nodiscard]] SDL_Renderer *GetRenderer() const;
};
} // namespace baert
