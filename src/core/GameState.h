#pragma once

#include "Board.h"

namespace tetris::core {

class GameState {
public:
    [[nodiscard]] const Board& board() const;
    [[nodiscard]] Board& board();

    void reset();

private:
    Board board_;
};

} // namespace tetris::core
