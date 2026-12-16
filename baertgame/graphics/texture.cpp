#include "baertgame/pch.hpp"
#include "texture.hpp"

#include "baertgame/dev/engine_loggers.hpp"
#include "renderer.hpp"

#include <SDL3_image/SDL_image.h>
#include <utility>

namespace baert
{

Texture::Texture(Renderer *renderer, SDL_Texture *tex, float2 size)
    : renderer(renderer), tex(tex), size(size)
{
}

std::expected<Texture, TextureError> Texture::Create(Renderer &renderer, const fs::path &path)
{
    SDL_Renderer *sdl_renderer = renderer.GetRenderer();

    const std::string path_str = path.string();
    SDL_Texture *tex = IMG_LoadTexture(sdl_renderer, path_str.c_str());
    if (!tex)
    {
        LOG_WARNING(assets_logger, "Failed to load texture {}: {}", path_str, SDL_GetError());
        return std::unexpected(TextureError::LoadFailed);
    }

    float width = 0.0f;
    float height = 0.0f;
    if (!SDL_GetTextureSize(tex, &width, &height))
    {
        LOG_WARNING(assets_logger, "Failed to get texture size for {}: {}", path_str, SDL_GetError());
        SDL_DestroyTexture(tex);
        return std::unexpected(TextureError::QuerySizeFailed);
    }

    if (!SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST))
    {
        LOG_WARNING(assets_logger, "Failed to set nearest scale mode for {}: {}", path_str, SDL_GetError());
    }

    return Texture(&renderer, tex, float2(width, height));
}

Texture::~Texture()
{
    if (tex)
        SDL_DestroyTexture(tex);
}

Texture::Texture(Texture &&other) noexcept
    : renderer(std::exchange(other.renderer, nullptr)),
      tex(std::exchange(other.tex, nullptr)),
      size(other.size)
{
}

Texture &Texture::operator=(Texture &&other) noexcept
{
    if (this != &other)
    {
        if (tex)
            SDL_DestroyTexture(tex);

        renderer = std::exchange(other.renderer, nullptr);
        tex = std::exchange(other.tex, nullptr);
        size = other.size;
    }
    return *this;
}

void Texture::Draw(float2 pos) const
{
    Draw(float4(pos.x, pos.y, size.x, size.y));
}

void Texture::Draw(float4 rect) const
{
    if (!tex || !renderer)
        return;

    const SDL_FRect dst{rect.x, rect.y, rect.z, rect.w};
    if (!SDL_RenderTexture(renderer->GetRenderer(), tex, nullptr, &dst))
    {
        LOG_WARNING(assets_logger, "Failed to draw texture: {}", SDL_GetError());
    }
}

void Texture::DrawRegion(float4 src, float4 dst) const
{
    if (!tex || !renderer)
        return;

    const SDL_FRect src_sdl{src.x, src.y, src.z, src.w};
    const SDL_FRect dst_sdl{dst.x, dst.y, dst.z, dst.w};
    if (!SDL_RenderTexture(renderer->GetRenderer(), tex, &src_sdl, &dst_sdl))
    {
        LOG_WARNING(assets_logger, "Failed to draw texture region: {}", SDL_GetError());
    }
}

void Texture::SetAlpha(uint8 alpha)
{
    if (tex && !SDL_SetTextureAlphaMod(tex, alpha))
    {
        LOG_WARNING(assets_logger, "Failed to set texture alpha: {}", SDL_GetError());
    }
}

float2 Texture::GetSize() const
{
    return size;
}

} // namespace baert
