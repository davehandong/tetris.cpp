#include "GameState.h"

namespace tetris::core {

const Board& GameState::board() const
{
    return board_;
}

Board& GameState::board()
{
    return board_;
}

void GameState::reset()
{
    board_.clear();
}

} // namespace tetris::core
