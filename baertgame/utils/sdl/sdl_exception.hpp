#pragma once
#include "baertgame/common.hpp"

#include <stdexcept>

namespace baert
{

class SdlException : public runtime_error
{
  public:
    SdlException();
    explicit SdlException(string_view message);

    const char *what() const noexcept override;
};

} // namespace baert
