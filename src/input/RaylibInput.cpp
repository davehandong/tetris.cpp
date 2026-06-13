#include "RaylibInput.h"

#include "raylib.h"

namespace tetris::input {

GameAction RaylibInput::pollAction() const
{
    if (IsKeyPressed(KEY_ESCAPE)) {
        return GameAction::Quit;
    }
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
        return GameAction::MoveLeft;
    }
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        return GameAction::MoveRight;
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        return GameAction::Rotate;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        return GameAction::SoftDrop;
    }
    if (IsKeyPressed(KEY_SPACE)) {
        return GameAction::HardDrop;
    }
    if (IsKeyPressed(KEY_P)) {
        return GameAction::Pause;
    }

    return GameAction::None;
}

} // namespace tetris::input
