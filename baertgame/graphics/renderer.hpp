#pragma once
#include "baertgame/platform/window.hpp"

namespace baert
{

class Renderer
{
    SDL_Renderer *renderer;

  public:
    Renderer(const Window &window);
    ~Renderer();

    SDL_Renderer *GetRenderer() const;
};
} // namespace baert
