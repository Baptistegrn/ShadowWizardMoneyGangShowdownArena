#include "renderer.hpp"

#include "baertgame/utils/sdl/sdl_exception.hpp"

namespace baert
{
Renderer::Renderer(const Window &window)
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
SDL_Renderer *Renderer::GetRenderer() const
{
    return renderer;
}
} // namespace baert