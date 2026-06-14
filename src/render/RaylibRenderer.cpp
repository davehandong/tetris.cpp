#include "RaylibRenderer.h"

#include "GameConfig.h"
#include "raylib.h"

namespace tetris::render {

void RaylibRenderer::draw(const core::GameState& state) const
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    drawBoard(state);
    drawActivePiece(state);
    drawGrid();

    EndDrawing();
}

void RaylibRenderer::drawBoard(const core::GameState& state) const
{
    const auto& board = state.board();

    for (int y = 0; y < config::BoardHeight; ++y) {
        for (int x = 0; x < config::BoardWidth; ++x) {
            if (!board.isCellOccupied(x, y)) {
                continue;
            }

            DrawRectangle(
                x * config::CellSize,
                y * config::CellSize,
                config::CellSize,
                config::CellSize,
                SKYBLUE);
        }
    }
}

void RaylibRenderer::drawActivePiece(const core::GameState& state) const
{
    for (const auto cell : state.activePiece().cells()) {
        DrawRectangle(
            cell.x * config::CellSize,
            cell.y * config::CellSize,
            config::CellSize,
            config::CellSize,
            BLUE);
    }
}

void RaylibRenderer::drawGrid() const
{
    for (int x = 0; x <= config::BoardWidth; ++x) {
        DrawLine(
            x * config::CellSize,
            0,
            x * config::CellSize,
            config::WindowHeight,
            LIGHTGRAY);
    }

    for (int y = 0; y <= config::BoardHeight; ++y) {
        DrawLine(
            0,
            y * config::CellSize,
            config::WindowWidth,
            y * config::CellSize,
            LIGHTGRAY);
    }
}

} // namespace tetris::render
