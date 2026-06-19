#pragma once

#include "InputState.h"

namespace tetris::input {

struct KeySnapshot {
    bool leftPressed{false};
    bool leftHeld{false};
    bool aPressed{false};
    bool aHeld{false};
    bool rightPressed{false};
    bool rightHeld{false};
    bool dPressed{false};
    bool dHeld{false};
    bool downHeld{false};
    bool sHeld{false};
    bool upPressed{false};
    bool wPressed{false};
    bool jPressed{false};
    bool kPressed{false};
    bool nPressed{false};
    bool mPressed{false};
    bool spacePressed{false};
    bool pPressed{false};
    bool rPressed{false};
    bool escapePressed{false};
};

[[nodiscard]] InputState mapKeySnapshotToInputState(const KeySnapshot& keys);

} // namespace tetris::input
