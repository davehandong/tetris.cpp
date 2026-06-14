#include "Tetromino.h"

namespace tetris::core {

namespace {

using Shape = std::array<GridPosition, 4>;

constexpr std::array<Shape, 7> BaseShapes{{
    Shape{{{0, 1}, {1, 1}, {2, 1}, {3, 1}}}, // I
    Shape{{{1, 0}, {2, 0}, {1, 1}, {2, 1}}}, // O
    Shape{{{1, 0}, {0, 1}, {1, 1}, {2, 1}}}, // T
    Shape{{{1, 0}, {2, 0}, {0, 1}, {1, 1}}}, // S
    Shape{{{0, 0}, {1, 0}, {1, 1}, {2, 1}}}, // Z
    Shape{{{0, 0}, {0, 1}, {1, 1}, {2, 1}}}, // J
    Shape{{{2, 0}, {0, 1}, {1, 1}, {2, 1}}}, // L
}};

[[nodiscard]] int typeIndex(TetrominoType type)
{
    return static_cast<int>(type);
}

[[nodiscard]] GridPosition rotateCell(GridPosition cell, TetrominoType type, int rotation)
{
    if (type == TetrominoType::O) {
        return cell;
    }

    for (int i = 0; i < rotation; ++i) {
        const int maxCoordinate = type == TetrominoType::I ? 3 : 2;
        cell = GridPosition{maxCoordinate - cell.y, cell.x};
    }

    return cell;
}

} // namespace

Tetromino::Tetromino() = default;

Tetromino::Tetromino(TetrominoType type)
    : type_(type)
{
}

TetrominoType Tetromino::type() const
{
    return type_;
}

GridPosition Tetromino::position() const
{
    return position_;
}

int Tetromino::rotation() const
{
    return rotation_;
}

std::array<GridPosition, 4> Tetromino::cells() const
{
    std::array<GridPosition, 4> result{};
    const auto& baseShape = BaseShapes[typeIndex(type_)];

    for (int i = 0; i < static_cast<int>(result.size()); ++i) {
        const auto rotated = rotateCell(baseShape[i], type_, rotation_);
        result[i] = GridPosition{
            position_.x + rotated.x,
            position_.y + rotated.y,
        };
    }

    return result;
}

void Tetromino::setPosition(GridPosition position)
{
    position_ = position;
}

void Tetromino::moveBy(int dx, int dy)
{
    position_.x += dx;
    position_.y += dy;
}

void Tetromino::rotate(RotationDirection direction)
{
    if (direction == RotationDirection::Clockwise) {
        rotation_ = (rotation_ + 1) % 4;
        return;
    }

    rotation_ = (rotation_ + 3) % 4;
}

} // namespace tetris::core
