#pragma once

#include "baertgame/platform/window.hpp"

#include <SDL3/SDL.h>
#include <string>

namespace baert
{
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

    void Draw(float x, float y) const;
    void Draw(float x, float y, float w, float h) const;
    void DrawRegion(const SDL_FRect& src, float x, float y, float w, float h) const;
    void SetAlpha(Uint8 alpha);

    float GetWidth() const { return width; }
    float GetHeight() const { return height; }

private:
    SDL_Renderer* renderer = nullptr;  // Appartient à window, on ne le détruit pas
    SDL_Texture*  tex      = nullptr;  // Appartient à nous, on la détruit
    float width  = 0;
    float height = 0;
};
}
