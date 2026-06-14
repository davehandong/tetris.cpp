#pragma once

#include "InputState.h"

namespace tetris::input {

class RaylibInput {
public:
    [[nodiscard]] InputState pollState() const;
};

} // namespace tetris::input
