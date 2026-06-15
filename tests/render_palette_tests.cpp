#include "TetrominoPalette.h"

#include <array>
#include <cassert>
#include <iostream>

#undef assert
#define assert(expression) \
    do { \
        if (!(expression)) { \
            std::cerr << "Assertion failed at line " << __LINE__ << ": " #expression << '\n'; \
            return 1; \
        } \
    } while (false)

using tetris::core::TetrominoType;
using tetris::render::colorForTetromino;

namespace {

bool sameColor(Color left, Color right)
{
    return left.r == right.r && left.g == right.g && left.b == right.b && left.a == right.a;
}

} // namespace

int main()
{
    const std::array<TetrominoType, 7> types{
        TetrominoType::I,
        TetrominoType::O,
        TetrominoType::T,
        TetrominoType::S,
        TetrominoType::Z,
        TetrominoType::J,
        TetrominoType::L,
    };

    for (std::size_t left = 0; left < types.size(); ++left) {
        for (std::size_t right = left + 1; right < types.size(); ++right) {
            assert(!sameColor(colorForTetromino(types[left]), colorForTetromino(types[right])));
        }
    }

    assert(sameColor(colorForTetromino(TetrominoType::I), Color{0, 188, 212, 255}));
    assert(sameColor(colorForTetromino(TetrominoType::O), Color{255, 214, 10, 255}));
    assert(sameColor(colorForTetromino(TetrominoType::T), Color{156, 89, 209, 255}));
    assert(sameColor(colorForTetromino(TetrominoType::S), Color{76, 175, 80, 255}));
    assert(sameColor(colorForTetromino(TetrominoType::Z), Color{239, 83, 80, 255}));
    assert(sameColor(colorForTetromino(TetrominoType::J), Color{66, 133, 244, 255}));
    assert(sameColor(colorForTetromino(TetrominoType::L), Color{255, 152, 0, 255}));

    return 0;
}
