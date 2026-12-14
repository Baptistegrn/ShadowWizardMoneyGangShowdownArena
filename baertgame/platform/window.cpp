#pragma once

#include "window.hpp"

#include <stdexcept>

namespace baert
{
Window::Window(const std::string &title, int width, int height) : width(width), height(height)
{
    // SDL3 : true if OK
    if (!SDL_Init(SDL_INIT_VIDEO))
        throw std::runtime_error(std::string("SDL_Init: ") + SDL_GetError());

    window = SDL_CreateWindow(title.c_str(), width, height, 0);
    if (!window)
        throw std::runtime_error(std::string("SDL_CreateWindow: ") + SDL_GetError());

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer)
        throw std::runtime_error(std::string("SDL_CreateRenderer: ") + SDL_GetError());
}

Window::~Window()
{
    if (renderer)
        SDL_DestroyRenderer(renderer);
    if (window)
        SDL_DestroyWindow(window);
    SDL_Quit();
}

void Window::PollEvents()
{
    SDL_Event e;
    while (SDL_PollEvent(&e))
    {
        if (e.type == SDL_EVENT_QUIT)
            open = false;
        if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE)
            open = false;
    }
}

void Window::Clear(Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    SDL_RenderClear(renderer);
}

void Window::Present()
{
    SDL_RenderPresent(renderer);
}
bool Window::IsOpen() const
{
    return open;
}
SDL_Renderer *Window::GetRenderer() const
{
    return renderer;
}
} // namespace baert