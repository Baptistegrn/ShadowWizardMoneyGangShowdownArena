
#include "window.hpp"

#include "baertgame/input/i_input.hpp"
#include "baertgame/utils/sdl/sdl_exception.hpp"

namespace baert
{
Window::Window(const std::string &title, int width, int height) : width(width), height(height)
{
    // SDL3 : true if OK
    if (!SDL_Init(SDL_INIT_VIDEO))
        throw SdlException("Failed to initialize SDL with video");

    window = SDL_CreateWindow(title.c_str(), width, height, 0);
    if (!window)
        throw SdlException("Failed to create window");
}

Window::~Window()
{
    if (window)
        SDL_DestroyWindow(window);
    SDL_Quit();
}

void Window::PollEvents(Input &input)
{
    SDL_Event e;
    while (SDL_PollEvent(&e))
    {
        if (e.type == SDL_EVENT_QUIT)
            open = false;
        if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE)
            open = false;
        input.ProcessEvent(e);
    }
}

SDL_Window *Window::GetWindow() const
{
    return window;
}

bool Window::IsOpen() const
{
    return open;
}
} // namespace baert