#pragma once

#include "InputState.h"

namespace tetris::input {

struct KeySnapshot {
    bool leftPressed{false};
    bool aPressed{false};
    bool rightPressed{false};
    bool dPressed{false};
    bool downHeld{false};
    bool sHeld{false};
    bool upPressed{false};
    bool wPressed{false};
    bool jPressed{false};
    bool kPressed{false};
    bool pPressed{false};
    bool rPressed{false};
    bool escapePressed{false};
};

[[nodiscard]] InputState mapKeySnapshotToInputState(const KeySnapshot& keys);

} // namespace tetris::input
