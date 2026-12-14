#include "texture.hpp"

#include <stdexcept>
#include <utility> // std::exchange
#include <SDL3_image/SDL_image.h>
namespace baert
{

Texture::Texture(Renderer *renderer, const std::string &path) : renderer(renderer)

{
    tex = IMG_LoadTexture(renderer->GetRenderer(), path.c_str());
    // Charge l'image et crée la texture GPU en un seul appel
    if (!tex)
        throw std::runtime_error("IMG_LoadTexture (" + path + "): " + SDL_GetError());

    SDL_GetTextureSize(tex, &width, &height);

    SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);
    // Pixel art net. SDL_SCALEMODE_LINEAR pour du lissé
}

Texture::~Texture()
{
    if (tex)
        SDL_DestroyTexture(tex);
    // Le renderer appartient à window : on n'y touche pas
}

Texture::Texture(Texture &&other) noexcept
    : renderer(other.renderer), tex(std::exchange(other.tex, nullptr)), width(other.width), height(other.height)
// std::exchange renvoie l'ancienne valeur et met nullptr dans other :
// son destructeur ne détruira rien
{
}

Texture &Texture::operator=(Texture &&other) noexcept
{
    if (this != &other)
    // Protection contre l'auto-affectation
    {
        if (tex)
            SDL_DestroyTexture(tex); // On libère l'ancienne

        renderer = other.renderer;
        tex = std::exchange(other.tex, nullptr);
        width = other.width;
        height = other.height;
    }
    return *this;
}

void Texture::Draw(float2 pos) const
{
    Draw(float4(pos.x, pos.y, width, height));
}

void Texture::Draw(float4 rect) const
{
    auto dst = SDL_FRect{rect.x, rect.y, rect.z, rect.w};
    SDL_RenderTexture(renderer->GetRenderer(), tex, nullptr, &dst);
    // source nullptr = toute l'image, dst = où et à quelle taille
}

void Texture::DrawRegion(float4 src, float4 rect) const
{
    auto dst = SDL_FRect{rect.x, rect.y, rect.z, rect.w};
    auto src_sdl = SDL_FRect{src.x, src.y, src.z, src.w};
    SDL_RenderTexture(renderer->GetRenderer(), tex, &src_sdl, &dst);
    // Seul le morceau "src" est dessiné
}

void Texture::SetAlpha(Uint8 alpha)
{
    SDL_SetTextureAlphaMod(tex, alpha);
    // 0 = invisible, 255 = opaque
}
float Texture::GetWidth() const
{
    return width;
}
float Texture::GetHeight() const
{
    return height;
}

} // namespace baert