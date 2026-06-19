#include "InputMapper.h"

namespace tetris::input {

InputState mapKeySnapshotToInputState(const KeySnapshot& keys)
{
    return InputState{
        .moveLeftPressed = keys.leftPressed || keys.aPressed,
        .moveLeftHeld = keys.leftHeld || keys.aHeld,
        .moveRightPressed = keys.rightPressed || keys.dPressed,
        .moveRightHeld = keys.rightHeld || keys.dHeld,
        .softDropHeld = keys.downHeld || keys.sHeld,
        .hardDropPressed = keys.upPressed || keys.wPressed,
        .rotateCounterClockwisePressed = keys.jPressed,
        .rotateClockwisePressed = keys.kPressed,
        .toggleNextPreviewPressed = keys.nPressed,
        .toggleMutePressed = keys.mPressed,
        .pausePressed = keys.spacePressed || keys.pPressed,
        .restartPressed = keys.rPressed,
        .quitPressed = keys.escapePressed,
    };
}

} // namespace tetris::input
