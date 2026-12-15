#pragma once

#include "input_types.hpp"

#include <vector>

namespace baert
{

class ButtonState
{
  public:
    explicit ButtonState(int count);

    void Press(int index);
    void Release(int index);
    void Clear(int index);
    void Update();
    bool Test(int index, Query query) const;

    void Reset();

  private:
    std::vector<bool> down;
    std::vector<bool> pressed;
    std::vector<bool> released;
};

} // namespace baert