#include "RaylibInput.h"

#include "InputMapper.h"
#include "raylib.h"

namespace tetris::input {

InputState RaylibInput::pollState() const
{
    return mapKeySnapshotToInputState(KeySnapshot{
        .leftPressed = IsKeyPressed(KEY_LEFT),
        .leftHeld = IsKeyDown(KEY_LEFT),
        .aPressed = IsKeyPressed(KEY_A),
        .aHeld = IsKeyDown(KEY_A),
        .rightPressed = IsKeyPressed(KEY_RIGHT),
        .rightHeld = IsKeyDown(KEY_RIGHT),
        .dPressed = IsKeyPressed(KEY_D),
        .dHeld = IsKeyDown(KEY_D),
        .downHeld = IsKeyDown(KEY_DOWN),
        .sHeld = IsKeyDown(KEY_S),
        .upPressed = IsKeyPressed(KEY_UP),
        .wPressed = IsKeyPressed(KEY_W),
        .jPressed = IsKeyPressed(KEY_J),
        .kPressed = IsKeyPressed(KEY_K),
        .nPressed = IsKeyPressed(KEY_N),
        .mPressed = IsKeyPressed(KEY_M),
        .spacePressed = IsKeyPressed(KEY_SPACE),
        .pPressed = IsKeyPressed(KEY_P),
        .rPressed = IsKeyPressed(KEY_R),
        .escapePressed = IsKeyPressed(KEY_ESCAPE),
    });
}

} // namespace tetris::input
