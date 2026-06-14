#pragma once

#include <array>

namespace tetris::core {

struct GridPosition {
    int x{0};
    int y{0};
};

enum class TetrominoType {
    I,
    O,
    T,
    S,
    Z,
    J,
    L
};

enum class RotationDirection {
    CounterClockwise,
    Clockwise
};

class Tetromino {
public:
    Tetromino();
    explicit Tetromino(TetrominoType type);

    [[nodiscard]] TetrominoType type() const;
    [[nodiscard]] GridPosition position() const;
    [[nodiscard]] int rotation() const;
    [[nodiscard]] std::array<GridPosition, 4> cells() const;

    void setPosition(GridPosition position);
    void moveBy(int dx, int dy);
    void rotate(RotationDirection direction);

private:
    TetrominoType type_{TetrominoType::T};
    GridPosition position_{3, 0};
    int rotation_{0};
};

} // namespace tetris::core
