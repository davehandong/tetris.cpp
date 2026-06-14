#include "GameState.h"

#include <cassert>

using tetris::core::GameState;

int main()
{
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
        GameState game;

        for (int i = 0; i < 20; ++i) {
            game.moveLeft();
        }

        const auto leftmost = game.activePiecePosition();
        assert(!game.moveLeft());
        assert(game.activePiecePosition().x == leftmost.x);
    }

    return 0;
}
