#pragma once
#include "baertgame/platform/window.hpp"

namespace baert
{

class Renderer
{
    SDL_Renderer *renderer = nullptr;

  public:
    Renderer(const Window &window);
    ~Renderer();

    /// Clear the current render target before drawing a frame.
    void Clear() const;

    /// Present the completed frame to the window.
    void Present() const;

    SDL_Renderer *GetRenderer() const;
};
} // namespace baert
