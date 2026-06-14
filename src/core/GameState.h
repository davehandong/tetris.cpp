#pragma once

#include "Board.h"
#include "PieceGenerator.h"
#include "Tetromino.h"

namespace tetris::core {

enum class GamePhase {
    Playing,
    LineClearing,
    GameOver
};

struct RotationInfo {
    bool succeeded{false};
    bool usedKick{false};
    int kickIndex{0};
    TetrominoType pieceType{TetrominoType::T};
    RotationDirection direction{RotationDirection::Clockwise};
    int fromRotation{0};
    int toRotation{0};
};

enum class LockSpinType {
    None,
    TSpinMini,
    TSpin
};

struct LockResult {
    TetrominoType pieceType{TetrominoType::T};
    LockSpinType spinType{LockSpinType::None};
};

class GameState {
public:
    GameState();
    explicit GameState(PieceGenerator pieceGenerator);

    [[nodiscard]] const Board& board() const;
    [[nodiscard]] Board& board();
    [[nodiscard]] const Tetromino& activePiece() const;
    [[nodiscard]] GridPosition activePiecePosition() const;
    [[nodiscard]] TetrominoType nextPieceType() const;
    [[nodiscard]] const RotationInfo& lastRotation() const;
    [[nodiscard]] const LockResult& lastLockResult() const;
    [[nodiscard]] GamePhase phase() const;
    [[nodiscard]] bool isLineClearingRow(int y) const;
    [[nodiscard]] int score() const;
    [[nodiscard]] int linesCleared() const;
    [[nodiscard]] int piecesLocked() const;
    [[nodiscard]] int level() const;
    [[nodiscard]] float gravityDropIntervalSeconds() const;

    void update(float deltaSeconds);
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
    PieceGenerator pieceGenerator_;
    TetrominoType nextPieceType_{TetrominoType::T};
    RotationInfo lastRotation_{};
    LockResult lastLockResult_{};
    GamePhase phase_{GamePhase::Playing};
    std::array<bool, config::BoardHeight> clearingRows_{};
    float lockDelaySeconds_{0.0F};
    int lockDelayResetCount_{0};
    float lineClearDelaySeconds_{0.0F};
    bool lastSuccessfulActionWasRotation_{false};
    int score_{0};
    int linesCleared_{0};
    int piecesLocked_{0};

    [[nodiscard]] bool canPlace(const Tetromino& piece) const;
    [[nodiscard]] bool isOccupiedOrOutsideBoard(GridPosition position) const;
    [[nodiscard]] LockResult buildLockResult() const;
    [[nodiscard]] LockSpinType classifyTSpin() const;
    [[nodiscard]] bool isActivePieceGrounded() const;
    void updateLockDelay(float deltaSeconds);
    void resetLockDelay();
    void resetLockDelayIfGrounded();
    bool tryMove(int dx, int dy);
    bool tryRotate(RotationDirection direction);
    void lockActivePiece();
    void updateStatsAfterLock(int clearedLineCount);
    [[nodiscard]] bool markFullLines();
    [[nodiscard]] int markedLineCount() const;
    void finishLineClear();
    [[nodiscard]] bool isLineFull(int y) const;
    void removeLine(int y);
    void initializePieceQueue();
    void spawnNextPiece();
};

} // namespace tetris::core
