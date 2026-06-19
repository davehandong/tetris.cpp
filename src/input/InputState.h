#pragma once

namespace tetris::input {

struct InputState {
    bool moveLeftPressed{false};
    bool moveLeftHeld{false};
    bool moveRightPressed{false};
    bool moveRightHeld{false};
    bool softDropHeld{false};
    bool hardDropPressed{false};
    bool rotateCounterClockwisePressed{false};
    bool rotateClockwisePressed{false};
    bool toggleNextPreviewPressed{false};
    bool toggleMutePressed{false};
    bool pausePressed{false};
    bool restartPressed{false};
    bool quitPressed{false};
};

} // namespace tetris::input
