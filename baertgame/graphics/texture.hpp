#pragma once

#include "baertgame/platform/window.hpp"

#include <hlsl++.h>
#include <SDL3/SDL.h>
#include <string>

namespace baert
{
using namespace hlslpp;

class Texture
{
public:
    Texture(Window& win, const std::string& path);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    // Copie interdite (double destruction du pointeur SDL sinon)

    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;
    // Déplacement autorisé : on vole les ressources de l'autre objet

    /// draw texture at point pos.x and pos.y with original size
    void Draw(float2 pos) const;

    /// draw texture at rect.x rect.y with width rect.z and rect.w
    void Draw(float4 rect) const;

    /// draw texture region src at point rect.x and rect.y with width rect.z and rect.w
    void DrawRegion(float4 src, float4 rect) const;

    void SetAlpha(Uint8 alpha);

    float GetWidth() const;
    float GetHeight() const;

  private:
    SDL_Renderer* renderer = nullptr;  // Appartient à window, on ne le détruit pas
    SDL_Texture*  tex = nullptr;  // Appartient à nous, on la détruit
    float width  = 0;
    float height = 0;
};
}
