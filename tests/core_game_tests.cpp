#include "GameState.h"
#include "PieceGenerator.h"

#include <cassert>
#include <array>
#include <cmath>
#include <iostream>

#undef assert
#define assert(expression) \
    do { \
        if (!(expression)) { \
            std::cerr << "Assertion failed at line " << __LINE__ << ": " #expression << '\n'; \
            return 1; \
        } \
    } while (false)

using tetris::core::GameState;
using tetris::core::GamePhase;
using tetris::core::LockSpinType;
using tetris::core::PieceGenerator;
using tetris::core::RotationDirection;
using tetris::core::Tetromino;
using tetris::core::TetrominoType;

namespace {

void setUpSingleLineClear(GameState& game)
{
    game.board().clear();
    for (int x = 0; x < game.board().width(); ++x) {
        if (x < 3 || x > 5) {
            game.board().setCell(x, game.board().height() - 1, true);
        }
    }
}

void lockSingleLineClear(GameState& game)
{
    setUpSingleLineClear(game);
    game.hardDrop();
    if (game.phase() == GamePhase::LineClearing) {
        game.update(1.0F);
    }
}

bool nearlyEqual(float left, float right)
{
    return std::fabs(left - right) < 0.0001F;
}

} // namespace

int main()
{
    {
        Tetromino piece{TetrominoType::T};
        piece.setPosition({0, 0});
        piece.rotate(RotationDirection::Clockwise);

        const auto cells = piece.cells();

        assert(cells[0].x == 2 && cells[0].y == 1);
        assert(cells[1].x == 1 && cells[1].y == 0);
        assert(cells[2].x == 1 && cells[2].y == 1);
        assert(cells[3].x == 1 && cells[3].y == 2);
    }

    {
        Tetromino piece{TetrominoType::I};
        piece.setPosition({0, 0});
        piece.rotate(RotationDirection::Clockwise);

        const auto cells = piece.cells();

        assert(cells[0].x == 2 && cells[0].y == 0);
        assert(cells[1].x == 2 && cells[1].y == 1);
        assert(cells[2].x == 2 && cells[2].y == 2);
        assert(cells[3].x == 2 && cells[3].y == 3);
    }

    {
        PieceGenerator generator{std::array<int, 7>{0, 0, 0, 0, 0, 0, 1}, 123U};

        for (int i = 0; i < 20; ++i) {
            assert(generator.next() == TetrominoType::L);
        }
    }

    {
        PieceGenerator generator{123U};
        std::array<int, 7> counts{};

        for (int i = 0; i < 7; ++i) {
            ++counts[static_cast<int>(generator.next())];
        }

        for (const int count : counts) {
            assert(count == 1);
        }

        counts.fill(0);
        for (int i = 0; i < 14; ++i) {
            ++counts[static_cast<int>(generator.next())];
        }

        for (const int count : counts) {
            assert(count == 2);
        }
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 0, 0, 0, 0, 1}, 123U}};

        assert(game.activePiece().type() == TetrominoType::L);
        assert(game.nextPieceType() == TetrominoType::L);
    }

    {
        GameState game;
        const auto before = game.activePiecePosition();

        const bool moved = game.softDrop();
        const auto after = game.activePiecePosition();

        assert(moved);
        assert(after.x == before.x);
        assert(after.y == before.y + 1);
    }

    {
        GameState game;

        game.hardDrop();

        int occupiedCount = 0;
        for (int y = 0; y < game.board().height(); ++y) {
            for (int x = 0; x < game.board().width(); ++x) {
                if (game.board().isCellOccupied(x, y)) {
                    ++occupiedCount;
                }
            }
        }

        assert(occupiedCount == 4);
        assert(game.activePiecePosition().y == 0);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 0, 0, 0, 0, 1}, 123U}};

        game.hardDrop();

        int lCellCount = 0;
        for (int y = 0; y < game.board().height(); ++y) {
            for (int x = 0; x < game.board().width(); ++x) {
                if (game.board().cellType(x, y) == TetrominoType::L) {
                    ++lCellCount;
                }
            }
        }

        assert(lCellCount == 4);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        while (game.softDrop()) {
        }

        assert(game.phase() == GamePhase::Playing);
        assert(game.activePiecePosition().y == 18);

        game.update(0.49F);

        int occupiedCount = 0;
        for (int y = 0; y < game.board().height(); ++y) {
            for (int x = 0; x < game.board().width(); ++x) {
                if (game.board().isCellOccupied(x, y)) {
                    ++occupiedCount;
                }
            }
        }

        assert(occupiedCount == 0);
        assert(game.activePiecePosition().y == 18);

        game.update(0.02F);

        occupiedCount = 0;
        for (int y = 0; y < game.board().height(); ++y) {
            for (int x = 0; x < game.board().width(); ++x) {
                if (game.board().isCellOccupied(x, y)) {
                    ++occupiedCount;
                }
            }
        }

        assert(occupiedCount == 4);
        assert(game.activePiecePosition().y == 0);
        assert(game.piecesLocked() == 1);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        setUpSingleLineClear(game);

        game.hardDrop();

        assert(game.score() == 100);
        assert(game.linesCleared() == 1);
        assert(game.piecesLocked() == 1);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        assert(game.level() == 1);
        assert(nearlyEqual(game.gravityDropIntervalSeconds(), 0.60F));

        for (int i = 0; i < 10; ++i) {
            lockSingleLineClear(game);
        }

        assert(game.linesCleared() == 10);
        assert(game.level() == 2);
        assert(nearlyEqual(game.gravityDropIntervalSeconds(), 0.52F));
        assert(game.score() == 1000);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        for (int i = 0; i < 100; ++i) {
            lockSingleLineClear(game);
        }

        assert(game.linesCleared() == 100);
        assert(game.level() == 10);
        assert(nearlyEqual(game.gravityDropIntervalSeconds(), 0.08F));
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        game.board().setCell(4, 0, true);
        game.hardDrop();

        assert(game.phase() == GamePhase::GameOver);

        const int score = game.score();
        const int level = game.level();
        const int piecesLocked = game.piecesLocked();
        const auto nextPieceType = game.nextPieceType();

        game.update(10.0F);
        game.hardDrop();
        game.moveLeft();
        game.rotateClockwise();

        assert(game.phase() == GamePhase::GameOver);
        assert(game.score() == score);
        assert(game.level() == level);
        assert(game.piecesLocked() == piecesLocked);
        assert(game.nextPieceType() == nextPieceType);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        while (game.softDrop()) {
        }

        for (int i = 0; i < 15; ++i) {
            assert(i % 2 == 0 ? game.moveLeft() : game.moveRight());
            game.update(0.49F);
        }

        assert(game.moveRight());
        game.update(0.49F);

        int occupiedCount = 0;
        for (int y = 0; y < game.board().height(); ++y) {
            for (int x = 0; x < game.board().width(); ++x) {
                if (game.board().isCellOccupied(x, y)) {
                    ++occupiedCount;
                }
            }
        }

        assert(occupiedCount == 4);
    }

    {
        GameState game;

        for (int i = 0; i < 20; ++i) {
            game.moveLeft();
        }

        const auto leftmost = game.activePiecePosition();
        assert(!game.moveLeft());
        assert(game.activePiecePosition().x == leftmost.x);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        assert(game.rotateClockwise());

        for (int i = 0; i < 20; ++i) {
            game.moveLeft();
        }

        assert(game.activePiecePosition().x == -1);
        assert(game.rotateClockwise());
        assert(game.activePiecePosition().x == 0);
        assert(game.activePiece().rotation() == 2);
        assert(game.lastRotation().usedKick);
        assert(game.lastRotation().kickIndex == 1);
        assert(game.lastRotation().pieceType == TetrominoType::T);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        for (int i = 0; i < 20; ++i) {
            game.moveRight();
        }

        assert(game.activePiecePosition().x == 7);
        assert(game.rotateClockwise());
        assert(game.activePiecePosition().x == 7);
        assert(game.activePiece().rotation() == 1);
        assert(!game.lastRotation().usedKick);
        assert(game.lastRotation().kickIndex == 0);
        assert(game.lastRotation().pieceType == TetrominoType::T);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{1, 0, 0, 0, 0, 0, 0}, 123U}};

        assert(game.rotateClockwise());

        for (int i = 0; i < 20; ++i) {
            game.moveLeft();
        }

        assert(game.activePiecePosition().x == -2);
        assert(game.rotateClockwise());
        assert(game.activePiecePosition().x == 0);
        assert(game.activePiece().rotation() == 2);
        assert(game.lastRotation().usedKick);
        assert(game.lastRotation().kickIndex == 2);
        assert(game.lastRotation().pieceType == TetrominoType::I);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        for (int x = 0; x < game.board().width(); ++x) {
            if (x < 3 || x > 5) {
                game.board().setCell(x, game.board().height() - 1, true);
            }
        }

        game.hardDrop();

        assert(game.phase() == GamePhase::LineClearing);
        assert(game.isLineClearingRow(game.board().height() - 1));

        game.update(0.17F);

        int occupiedCount = 0;
        for (int y = 0; y < game.board().height(); ++y) {
            for (int x = 0; x < game.board().width(); ++x) {
                if (game.board().isCellOccupied(x, y)) {
                    ++occupiedCount;
                }
            }
        }

        assert(occupiedCount == 11);
        assert(game.phase() == GamePhase::LineClearing);

        game.update(0.01F);

        occupiedCount = 0;
        for (int y = 0; y < game.board().height(); ++y) {
            for (int x = 0; x < game.board().width(); ++x) {
                if (game.board().isCellOccupied(x, y)) {
                    ++occupiedCount;
                }
            }
        }

        assert(occupiedCount == 1);
        assert(game.board().isCellOccupied(4, game.board().height() - 1));
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        game.moveLeft();
        game.moveLeft();
        game.moveLeft();
        assert(game.rotateClockwise());

        const auto position = game.activePiecePosition();
        game.board().setCell(position.x + 0, position.y + 0, true);
        game.board().setCell(position.x + 2, position.y + 0, true);
        game.board().setCell(position.x + 2, position.y + 2, true);
        game.board().setCell(position.x + 1, position.y + 3, true);

        game.hardDrop();

        assert(game.lastLockResult().spinType == LockSpinType::TSpin);
        assert(game.lastLockResult().pieceType == TetrominoType::T);
        assert(game.score() == 400);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        game.moveLeft();
        game.moveLeft();
        game.moveLeft();
        assert(game.rotateClockwise());

        const auto position = game.activePiecePosition();
        game.board().setCell(position.x + 0, position.y + 0, true);
        game.board().setCell(position.x + 0, position.y + 2, true);
        game.board().setCell(position.x + 2, position.y + 2, true);
        game.board().setCell(position.x + 1, position.y + 3, true);

        game.hardDrop();

        assert(game.lastLockResult().spinType == LockSpinType::TSpinMini);
        assert(game.lastLockResult().pieceType == TetrominoType::T);
        assert(game.score() == 100);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 1, 0, 0, 0, 0}, 123U}};

        game.moveLeft();
        game.moveLeft();
        game.moveLeft();
        assert(game.rotateClockwise());
        assert(game.moveRight());

        const auto position = game.activePiecePosition();
        game.board().setCell(position.x + 0, position.y + 0, true);
        game.board().setCell(position.x + 2, position.y + 0, true);
        game.board().setCell(position.x + 0, position.y + 2, true);
        game.board().setCell(position.x + 1, position.y + 3, true);

        game.hardDrop();

        assert(game.lastLockResult().spinType == LockSpinType::None);
    }

    {
        GameState game{PieceGenerator{std::array<int, 7>{0, 0, 0, 0, 0, 0, 1}, 123U}};

        game.moveLeft();
        game.moveLeft();
        game.moveLeft();
        assert(game.rotateClockwise());
        const auto position = game.activePiecePosition();
        game.board().setCell(position.x + 0, position.y + 0, true);
        game.board().setCell(position.x + 2, position.y + 0, true);
        game.board().setCell(position.x + 0, position.y + 2, true);
        game.board().setCell(position.x + 1, position.y + 3, true);

        game.hardDrop();

        assert(game.lastLockResult().spinType == LockSpinType::None);
        assert(game.lastLockResult().pieceType == TetrominoType::L);
    }

    return 0;
}
