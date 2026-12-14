#include "sdl_exception.hpp"
#include <fmt/format.h>
#include <SDL3/SDL_error.h>

namespace baert
{
SdlException::SdlException() : runtime_error(fmt::format("SDL Error: {}", SDL_GetError()))
{
}
SdlException::SdlException(string_view message)
    : runtime_error(fmt::format("SDL error ({}): {}", message, SDL_GetError()))
{
}
const char *SdlException::what() const noexcept
{
    return runtime_error::what();
}
} // namespace baert