#include "TetrominoPalette.h"

namespace tetris::render {

Color colorForTetromino(core::TetrominoType type)
{
    switch (type) {
    case core::TetrominoType::I:
        return Color{0, 188, 212, 255};
    case core::TetrominoType::O:
        return Color{255, 214, 10, 255};
    case core::TetrominoType::T:
        return Color{156, 89, 209, 255};
    case core::TetrominoType::S:
        return Color{76, 175, 80, 255};
    case core::TetrominoType::Z:
        return Color{239, 83, 80, 255};
    case core::TetrominoType::J:
        return Color{66, 133, 244, 255};
    case core::TetrominoType::L:
        return Color{255, 152, 0, 255};
    }

    return BLUE;
}

} // namespace tetris::render
