#pragma once

#include <array>
#include <optional>

#include "GameConfig.h"
#include "Tetromino.h"

namespace tetris::core {

class Board {
public:
    [[nodiscard]] static constexpr int width() { return config::BoardWidth; }
    [[nodiscard]] static constexpr int height() { return config::BoardHeight; }

    [[nodiscard]] bool isCellOccupied(int x, int y) const;
    [[nodiscard]] std::optional<TetrominoType> cellType(int x, int y) const;
    void setCell(int x, int y, bool occupied);
    void setCell(int x, int y, TetrominoType type);
    void clear();

private:
    std::array<std::optional<TetrominoType>, config::BoardWidth * config::BoardHeight> cells_{};

    [[nodiscard]] static int indexOf(int x, int y);
    [[nodiscard]] static bool isInside(int x, int y);
};

} // namespace tetris::core
