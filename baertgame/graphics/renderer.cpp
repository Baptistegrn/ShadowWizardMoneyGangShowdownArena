#include "baertgame/pch.hpp"
#include "renderer.hpp"

#include "baertgame/dev/engine_loggers.hpp"
#include "baertgame/utils/sdl/sdl_exception.hpp"

namespace baert
{
Renderer::Renderer(const Window &window) : asset_manager(*this)
{
    renderer = SDL_CreateRenderer(window.GetWindow(), nullptr);
    if (!renderer)
        throw SdlException("Failed to create renderer");
}
Renderer::~Renderer()
{
    if (renderer)
        SDL_DestroyRenderer(renderer);
}

void Renderer::Clear() const
{
    if (!SDL_RenderClear(renderer))
        throw SdlException("Failed to clear renderer");
}

void Renderer::Present() const
{
    if (!SDL_RenderPresent(renderer))
        throw SdlException("Failed to present renderer");
}

void Renderer::Draw(std::string_view name, float2 pos) const
{
    if (auto tex = asset_manager.GetTexture(name))
    {
        (*tex)->Draw(pos);
    }
}

void Renderer::Draw(std::string_view name, float4 rect) const
{
    if (auto tex = asset_manager.GetTexture(name))
    {
        (*tex)->Draw(rect);
    }
}

void Renderer::DrawRegion(std::string_view name, float4 src, float4 dst) const
{
    if (auto tex = asset_manager.GetTexture(name))
    {
        (*tex)->DrawRegion(src, dst);
    }
}

AssetManager &Renderer::GetAssetManager()
{
    return asset_manager;
}

const AssetManager &Renderer::GetAssetManager() const
{
    return asset_manager;
}

SDL_Renderer *Renderer::GetRenderer() const
{
    return renderer;
}
} // namespace baert
