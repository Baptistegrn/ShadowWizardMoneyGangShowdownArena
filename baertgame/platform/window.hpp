#pragma once

#include <SDL3/SDL.h>
#include <string>

namespace baert
{
class Input;

class Window
{

  public:
    Window(const std::string &title, int width, int height);
    ~Window();

    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;

    void PollEvents(Input &input);
    SDL_Window *GetWindow() const;

    bool IsOpen() const;

  private:
    SDL_Window *window = nullptr;
    int width;
    int height;
    bool open = true;
};
}; // namespace baert
