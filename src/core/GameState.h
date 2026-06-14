#pragma once

#include "Board.h"
#include "Tetromino.h"

namespace tetris::core {

class GameState {
public:
    [[nodiscard]] const Board& board() const;
    [[nodiscard]] Board& board();
    [[nodiscard]] const Tetromino& activePiece() const;
    [[nodiscard]] GridPosition activePiecePosition() const;

    void reset();
    bool moveLeft();
    bool moveRight();
    bool softDrop();
    void hardDrop();
    bool rotateClockwise();
    bool rotateCounterClockwise();

private:
    Board board_;
    Tetromino activePiece_{TetrominoType::T};

    [[nodiscard]] bool canPlace(const Tetromino& piece) const;
    bool tryMove(int dx, int dy);
    bool tryRotate(RotationDirection direction);
    void lockActivePiece();
    void spawnNextPiece();
};

} // namespace tetris::core
