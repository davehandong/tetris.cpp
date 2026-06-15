#include "Board.h"

#include <algorithm>

namespace tetris::core {

bool Board::isCellOccupied(int x, int y) const
{
    if (!isInside(x, y)) {
        return false;
    }

    return cells_[indexOf(x, y)].has_value();
}

std::optional<TetrominoType> Board::cellType(int x, int y) const
{
    if (!isInside(x, y)) {
        return std::nullopt;
    }

    return cells_[indexOf(x, y)];
}

void Board::setCell(int x, int y, bool occupied)
{
    if (!isInside(x, y)) {
        return;
    }

    cells_[indexOf(x, y)] = occupied ? std::optional<TetrominoType>{TetrominoType::T} : std::nullopt;
}

void Board::setCell(int x, int y, TetrominoType type)
{
    if (!isInside(x, y)) {
        return;
    }

    cells_[indexOf(x, y)] = type;
}

void Board::clear()
{
    std::fill(cells_.begin(), cells_.end(), std::nullopt);
}

int Board::indexOf(int x, int y)
{
    return y * config::BoardWidth + x;
}

bool Board::isInside(int x, int y)
{
    return x >= 0 && x < config::BoardWidth && y >= 0 && y < config::BoardHeight;
}

} // namespace tetris::core
