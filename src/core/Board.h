#pragma once

#include <array>

#include "GameConfig.h"

namespace tetris::core {

class Board {
public:
    [[nodiscard]] bool isCellOccupied(int x, int y) const;
    void setCell(int x, int y, bool occupied);
    void clear();

private:
    std::array<bool, config::BoardWidth * config::BoardHeight> cells_{};

    [[nodiscard]] static int indexOf(int x, int y);
    [[nodiscard]] static bool isInside(int x, int y);
};

} // namespace tetris::core
