#pragma once

#include "Tetromino.h"
#include "raylib.h"

namespace tetris::render {

[[nodiscard]] Color colorForTetromino(core::TetrominoType type);

} // namespace tetris::render
