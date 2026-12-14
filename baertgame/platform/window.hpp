#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string.h>
#include <string>

namespace baert
{

class Window
{

  public:
    Window(const std::string &title, int width, int height);
    ~Window();
    void PollEvents();
    void Clear(Uint8 r = 0, Uint8 g = 0, Uint8 b = 0, Uint8 a = 255);
    void Present();

    bool IsOpen() const
    {
        return open;
    }
    SDL_Renderer *GetRenderer() const
    {
        return renderer;
    }

  private:
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    int width;
    int height;
    bool open = true;
};
}; // namespace baert
