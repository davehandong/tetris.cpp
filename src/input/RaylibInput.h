#pragma once

namespace tetris::input {

enum class GameAction {
    None,
    MoveLeft,
    MoveRight,
    Rotate,
    SoftDrop,
    HardDrop,
    Pause,
    Quit
};

class RaylibInput {
public:
    [[nodiscard]] GameAction pollAction() const;
};

} // namespace tetris::input
