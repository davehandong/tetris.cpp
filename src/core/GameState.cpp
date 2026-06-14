#include "GameState.h"

#include "GameConfig.h"

#include <array>

namespace tetris::core {

namespace {

using KickTable = std::array<GridPosition, 5>;

[[nodiscard]] KickTable kickTableForJlSTz(int fromRotation, int toRotation)
{
    if (fromRotation == 0 && toRotation == 1) {
        return KickTable{{{0, 0}, {-1, 0}, {-1, -1}, {0, 2}, {-1, 2}}};
    }

    if (fromRotation == 1 && toRotation == 0) {
        return KickTable{{{0, 0}, {1, 0}, {1, 1}, {0, -2}, {1, -2}}};
    }

    if (fromRotation == 1 && toRotation == 2) {
        return KickTable{{{0, 0}, {1, 0}, {1, 1}, {0, -2}, {1, -2}}};
    }

    if (fromRotation == 2 && toRotation == 1) {
        return KickTable{{{0, 0}, {-1, 0}, {-1, -1}, {0, 2}, {-1, 2}}};
    }

    if (fromRotation == 2 && toRotation == 3) {
        return KickTable{{{0, 0}, {1, 0}, {1, -1}, {0, 2}, {1, 2}}};
    }

    if (fromRotation == 3 && toRotation == 2) {
        return KickTable{{{0, 0}, {-1, 0}, {-1, 1}, {0, -2}, {-1, -2}}};
    }

    if (fromRotation == 3 && toRotation == 0) {
        return KickTable{{{0, 0}, {-1, 0}, {-1, 1}, {0, -2}, {-1, -2}}};
    }

    return KickTable{{{0, 0}, {1, 0}, {1, -1}, {0, 2}, {1, 2}}};
}

[[nodiscard]] KickTable kickTableForI(int fromRotation, int toRotation)
{
    if (fromRotation == 0 && toRotation == 1) {
        return KickTable{{{0, 0}, {-2, 0}, {1, 0}, {-2, 1}, {1, -2}}};
    }

    if (fromRotation == 1 && toRotation == 0) {
        return KickTable{{{0, 0}, {2, 0}, {-1, 0}, {2, -1}, {-1, 2}}};
    }

    if (fromRotation == 1 && toRotation == 2) {
        return KickTable{{{0, 0}, {-1, 0}, {2, 0}, {-1, -2}, {2, 1}}};
    }

    if (fromRotation == 2 && toRotation == 1) {
        return KickTable{{{0, 0}, {1, 0}, {-2, 0}, {1, 2}, {-2, -1}}};
    }

    if (fromRotation == 2 && toRotation == 3) {
        return KickTable{{{0, 0}, {2, 0}, {-1, 0}, {2, -1}, {-1, 2}}};
    }

    if (fromRotation == 3 && toRotation == 2) {
        return KickTable{{{0, 0}, {-2, 0}, {1, 0}, {-2, 1}, {1, -2}}};
    }

    if (fromRotation == 3 && toRotation == 0) {
        return KickTable{{{0, 0}, {1, 0}, {-2, 0}, {1, 2}, {-2, -1}}};
    }

    return KickTable{{{0, 0}, {-1, 0}, {2, 0}, {-1, -2}, {2, 1}}};
}

[[nodiscard]] KickTable kickTableFor(TetrominoType type, int fromRotation, int toRotation)
{
    if (type == TetrominoType::I) {
        return kickTableForI(fromRotation, toRotation);
    }

    if (type == TetrominoType::O) {
        return KickTable{{{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}};
    }

    return kickTableForJlSTz(fromRotation, toRotation);
}

} // namespace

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

const RotationInfo& GameState::lastRotation() const
{
    return lastRotation_;
}

GamePhase GameState::phase() const
{
    return phase_;
}

bool GameState::isLineClearingRow(int y) const
{
    if (y < 0 || y >= Board::height()) {
        return false;
    }

    return clearingRows_[y];
}

void GameState::update(float deltaSeconds)
{
    if (phase_ == GamePhase::LineClearing) {
        lineClearDelaySeconds_ += deltaSeconds;

        if (lineClearDelaySeconds_ >= config::LineClearDelaySeconds) {
            finishLineClear();
        }

        return;
    }

    updateLockDelay(deltaSeconds);
}

void GameState::reset()
{
    board_.clear();
    phase_ = GamePhase::Playing;
    clearingRows_.fill(false);
    resetLockDelay();
    lineClearDelaySeconds_ = 0.0F;
    spawnNextPiece();
}

bool GameState::moveLeft()
{
    if (phase_ != GamePhase::Playing) {
        return false;
    }

    const bool moved = tryMove(-1, 0);
    if (moved) {
        resetLockDelayIfGrounded();
    }

    return moved;
}

bool GameState::moveRight()
{
    if (phase_ != GamePhase::Playing) {
        return false;
    }

    const bool moved = tryMove(1, 0);
    if (moved) {
        resetLockDelayIfGrounded();
    }

    return moved;
}

bool GameState::softDrop()
{
    if (phase_ != GamePhase::Playing) {
        return false;
    }

    if (tryMove(0, 1)) {
        resetLockDelay();
        return true;
    }

    updateLockDelay(0.0F);
    return false;
}

void GameState::hardDrop()
{
    if (phase_ != GamePhase::Playing) {
        return;
    }

    while (tryMove(0, 1)) {
    }

    resetLockDelay();
    lockActivePiece();
}

bool GameState::rotateClockwise()
{
    if (phase_ != GamePhase::Playing) {
        return false;
    }

    const bool rotated = tryRotate(RotationDirection::Clockwise);
    if (rotated) {
        resetLockDelayIfGrounded();
    }

    return rotated;
}

bool GameState::rotateCounterClockwise()
{
    if (phase_ != GamePhase::Playing) {
        return false;
    }

    const bool rotated = tryRotate(RotationDirection::CounterClockwise);
    if (rotated) {
        resetLockDelayIfGrounded();
    }

    return rotated;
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

bool GameState::isActivePieceGrounded() const
{
    auto dropped = activePiece_;
    dropped.moveBy(0, 1);
    return !canPlace(dropped);
}

void GameState::updateLockDelay(float deltaSeconds)
{
    if (!isActivePieceGrounded()) {
        resetLockDelay();
        return;
    }

    lockDelaySeconds_ += deltaSeconds;

    if (lockDelaySeconds_ >= config::LockDelaySeconds) {
        lockActivePiece();
    }
}

void GameState::resetLockDelay()
{
    lockDelaySeconds_ = 0.0F;
    lockDelayResetCount_ = 0;
}

void GameState::resetLockDelayIfGrounded()
{
    if (!isActivePieceGrounded()) {
        resetLockDelay();
        return;
    }

    if (lockDelayResetCount_ >= config::MaxLockDelayResets) {
        return;
    }

    lockDelaySeconds_ = 0.0F;
    ++lockDelayResetCount_;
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
    const int fromRotation = activePiece_.rotation();
    auto rotated = activePiece_;
    rotated.rotate(direction);
    const int toRotation = rotated.rotation();
    const auto offsets = kickTableFor(rotated.type(), fromRotation, toRotation);

    for (int i = 0; i < static_cast<int>(offsets.size()); ++i) {
        auto kicked = rotated;
        kicked.moveBy(offsets[i].x, offsets[i].y);

        if (canPlace(kicked)) {
            activePiece_ = kicked;
            lastRotation_ = RotationInfo{
                .succeeded = true,
                .usedKick = i != 0,
                .kickIndex = i,
                .pieceType = activePiece_.type(),
                .direction = direction,
                .fromRotation = fromRotation,
                .toRotation = toRotation,
            };
            return true;
        }
    }

    lastRotation_ = RotationInfo{
        .succeeded = false,
        .usedKick = false,
        .kickIndex = 0,
        .pieceType = activePiece_.type(),
        .direction = direction,
        .fromRotation = fromRotation,
        .toRotation = toRotation,
    };
    return false;
}

void GameState::lockActivePiece()
{
    for (const auto cell : activePiece_.cells()) {
        board_.setCell(cell.x, cell.y, true);
    }

    resetLockDelay();

    if (markFullLines()) {
        phase_ = GamePhase::LineClearing;
        lineClearDelaySeconds_ = 0.0F;
        return;
    }

    spawnNextPiece();
}

bool GameState::markFullLines()
{
    clearingRows_.fill(false);
    bool hasFullLine = false;

    for (int y = Board::height() - 1; y >= 0; --y) {
        if (isLineFull(y)) {
            clearingRows_[y] = true;
            hasFullLine = true;
        }
    }

    return hasFullLine;
}

void GameState::finishLineClear()
{
    for (int y = Board::height() - 1; y >= 0; --y) {
        if (!clearingRows_[y]) {
            continue;
        }

        removeLine(y);
        for (int row = y; row > 0; --row) {
            clearingRows_[row] = clearingRows_[row - 1];
        }
        clearingRows_[0] = false;
        ++y;
    }

    clearingRows_.fill(false);
    lineClearDelaySeconds_ = 0.0F;
    phase_ = GamePhase::Playing;
    spawnNextPiece();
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
    lastRotation_ = RotationInfo{};
    resetLockDelay();
}

} // namespace tetris::core
