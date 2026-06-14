#include "GameState.h"

namespace tetris::core {

GameState::GameState()
{
    spawnNextPiece();
}

GameState::GameState(PieceGenerator pieceGenerator)
    : pieceGenerator_(pieceGenerator)
{
    spawnNextPiece();
}

const Board& GameState::board() const
{
    return board_;
}

Board& GameState::board()
{
    return board_;
}

const Tetromino& GameState::activePiece() const
{
    return activePiece_;
}

GridPosition GameState::activePiecePosition() const
{
    return activePiece_.position();
}

void GameState::reset()
{
    board_.clear();
    spawnNextPiece();
}

bool GameState::moveLeft()
{
    return tryMove(-1, 0);
}

bool GameState::moveRight()
{
    return tryMove(1, 0);
}

bool GameState::softDrop()
{
    if (tryMove(0, 1)) {
        return true;
    }

    lockActivePiece();
    spawnNextPiece();
    return false;
}

void GameState::hardDrop()
{
    while (tryMove(0, 1)) {
    }

    lockActivePiece();
    spawnNextPiece();
}

bool GameState::rotateClockwise()
{
    return tryRotate(RotationDirection::Clockwise);
}

bool GameState::rotateCounterClockwise()
{
    return tryRotate(RotationDirection::CounterClockwise);
}

bool GameState::canPlace(const Tetromino& piece) const
{
    for (const auto cell : piece.cells()) {
        if (cell.x < 0 || cell.x >= Board::width() || cell.y < 0 || cell.y >= Board::height()) {
            return false;
        }

        if (board_.isCellOccupied(cell.x, cell.y)) {
            return false;
        }
    }

    return true;
}

bool GameState::tryMove(int dx, int dy)
{
    auto moved = activePiece_;
    moved.moveBy(dx, dy);

    if (!canPlace(moved)) {
        return false;
    }

    activePiece_ = moved;
    return true;
}

bool GameState::tryRotate(RotationDirection direction)
{
    auto rotated = activePiece_;
    rotated.rotate(direction);

    if (!canPlace(rotated)) {
        return false;
    }

    activePiece_ = rotated;
    return true;
}

void GameState::lockActivePiece()
{
    for (const auto cell : activePiece_.cells()) {
        board_.setCell(cell.x, cell.y, true);
    }

    clearFullLines();
}

void GameState::clearFullLines()
{
    for (int y = Board::height() - 1; y >= 0; --y) {
        if (!isLineFull(y)) {
            continue;
        }

        removeLine(y);
        ++y;
    }
}

bool GameState::isLineFull(int y) const
{
    for (int x = 0; x < Board::width(); ++x) {
        if (!board_.isCellOccupied(x, y)) {
            return false;
        }
    }

    return true;
}

void GameState::removeLine(int y)
{
    for (int row = y; row > 0; --row) {
        for (int x = 0; x < Board::width(); ++x) {
            board_.setCell(x, row, board_.isCellOccupied(x, row - 1));
        }
    }

    for (int x = 0; x < Board::width(); ++x) {
        board_.setCell(x, 0, false);
    }
}

void GameState::spawnNextPiece()
{
    activePiece_ = Tetromino{pieceGenerator_.next()};
    activePiece_.setPosition(GridPosition{3, 0});
}

} // namespace tetris::core
