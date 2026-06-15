#include "RaylibRenderer.h"

#include "GameConfig.h"
#include "TetrominoPalette.h"
#include "raylib.h"

#include <string>

namespace tetris::render {

namespace {

[[nodiscard]] const char* spinTypeText(core::LockSpinType spinType)
{
    if (spinType == core::LockSpinType::TSpin) {
        return "T-SPIN";
    }

    if (spinType == core::LockSpinType::TSpinMini) {
        return "MINI T-SPIN";
    }

    return "NONE";
}

} // namespace

void RaylibRenderer::draw(const core::GameState& state, bool showNextPreview, app::GameFlowMode flowMode) const
{
    BeginDrawing();
    ClearBackground(Color{245, 247, 250, 255});

    if (state.phase() == core::GamePhase::GameOver) {
        drawGameOverOverlay();
    } else if (flowMode == app::GameFlowMode::StartScreen) {
        drawStartOverlay();
    } else if (flowMode == app::GameFlowMode::Paused) {
        drawPauseOverlay();
    } else {
        drawBoard(state);
        drawActivePiece(state);
        drawGrid();
    }

    drawSidePanel(state, showNextPreview);

    EndDrawing();
}

void RaylibRenderer::drawBoard(const core::GameState& state) const
{
    const auto& board = state.board();
    const bool flashOn = static_cast<int>(GetTime() * 16.0) % 2 == 0;

    for (int y = 0; y < config::BoardHeight; ++y) {
        for (int x = 0; x < config::BoardWidth; ++x) {
            const auto cellType = board.cellType(x, y);
            if (!cellType) {
                continue;
            }

            DrawRectangle(
                x * config::CellSize,
                y * config::CellSize,
                config::CellSize,
                config::CellSize,
                state.isLineClearingRow(y) && flashOn ? RAYWHITE : colorForTetromino(*cellType));
        }
    }
}

void RaylibRenderer::drawActivePiece(const core::GameState& state) const
{
    if (state.phase() != core::GamePhase::Playing) {
        return;
    }

    for (const auto cell : state.activePiece().cells()) {
        DrawRectangle(
            cell.x * config::CellSize,
            cell.y * config::CellSize,
            config::CellSize,
            config::CellSize,
            colorForTetromino(state.activePiece().type()));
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
            config::BoardPixelWidth,
            y * config::CellSize,
            LIGHTGRAY);
    }
}

void RaylibRenderer::drawStartOverlay() const
{
    DrawRectangle(0, 0, config::BoardPixelWidth, config::WindowHeight, Color{16, 24, 30, 255});

    const char* title = "TETRIS";
    const int titleFontSize = 42;
    const int titleWidth = MeasureText(title, titleFontSize);
    DrawText(
        title,
        (config::BoardPixelWidth - titleWidth) / 2,
        config::WindowHeight / 2 - 56,
        titleFontSize,
        RAYWHITE);

    const char* hint = "Press SPACE to start";
    const int hintFontSize = 18;
    const int hintWidth = MeasureText(hint, hintFontSize);
    DrawText(
        hint,
        (config::BoardPixelWidth - hintWidth) / 2,
        config::WindowHeight / 2 + 8,
        hintFontSize,
        LIGHTGRAY);
}

void RaylibRenderer::drawPauseOverlay() const
{
    DrawRectangle(0, 0, config::BoardPixelWidth, config::WindowHeight, Color{18, 22, 31, 255});

    const char* title = "PAUSED";
    const int titleFontSize = 34;
    const int titleWidth = MeasureText(title, titleFontSize);
    DrawText(
        title,
        (config::BoardPixelWidth - titleWidth) / 2,
        config::WindowHeight / 2 - 42,
        titleFontSize,
        RAYWHITE);

    const char* hint = "Press SPACE to resume";
    const int hintFontSize = 18;
    const int hintWidth = MeasureText(hint, hintFontSize);
    DrawText(
        hint,
        (config::BoardPixelWidth - hintWidth) / 2,
        config::WindowHeight / 2 + 6,
        hintFontSize,
        LIGHTGRAY);
}

void RaylibRenderer::drawGameOverOverlay() const
{
    DrawRectangle(0, 0, config::BoardPixelWidth, config::WindowHeight, Color{25, 20, 24, 255});

    const char* title = "GAME OVER";
    const int titleFontSize = 32;
    const int titleWidth = MeasureText(title, titleFontSize);
    DrawText(
        title,
        (config::BoardPixelWidth - titleWidth) / 2,
        config::WindowHeight / 2 - 42,
        titleFontSize,
        RAYWHITE);

    const char* hint = "Press R to restart";
    const int hintFontSize = 18;
    const int hintWidth = MeasureText(hint, hintFontSize);
    DrawText(
        hint,
        (config::BoardPixelWidth - hintWidth) / 2,
        config::WindowHeight / 2 + 6,
        hintFontSize,
        LIGHTGRAY);
}

void RaylibRenderer::drawSidePanel(const core::GameState& state, bool showNextPreview) const
{
    const int panelX = config::BoardPixelWidth;
    DrawRectangle(panelX, 0, config::SidePanelWidth, config::WindowHeight, Color{31, 36, 48, 255});
    DrawLine(panelX, 0, panelX, config::WindowHeight, Color{20, 23, 31, 255});

    const int contentX = panelX + config::SidePanelPadding;
    int y = config::SidePanelPadding;

    DrawText("NEXT", contentX, y, 20, RAYWHITE);
    DrawText(showNextPreview ? "ON" : "OFF", contentX + 94, y + 2, 16, showNextPreview ? LIME : LIGHTGRAY);
    y += 34;

    DrawRectangleLines(contentX, y, 124, 104, Color{83, 91, 111, 255});
    if (showNextPreview) {
        drawNextPiecePreview(state.nextPieceType(), contentX + 14, y + 10);
    } else {
        DrawText("HIDDEN", contentX + 26, y + 42, 16, GRAY);
    }

    drawStats(state, contentX, y + 136);
}

void RaylibRenderer::drawNextPiecePreview(core::TetrominoType type, int originX, int originY) const
{
    constexpr int previewCellSize = 22;
    core::Tetromino piece{type};
    piece.setPosition({0, 0});

    for (const auto cell : piece.cells()) {
        DrawRectangle(
            originX + cell.x * previewCellSize,
            originY + cell.y * previewCellSize,
            previewCellSize,
            previewCellSize,
            colorForTetromino(type));
        DrawRectangleLines(
            originX + cell.x * previewCellSize,
            originY + cell.y * previewCellSize,
            previewCellSize,
            previewCellSize,
            Color{21, 50, 112, 255});
    }
}

void RaylibRenderer::drawStats(const core::GameState& state, int originX, int originY) const
{
    DrawText("STATS", originX, originY, 20, RAYWHITE);

    int y = originY + 34;
    DrawText("SCORE", originX, y, 14, LIGHTGRAY);
    DrawText(std::to_string(state.score()).c_str(), originX, y + 18, 22, RAYWHITE);

    y += 58;
    DrawText("LINES", originX, y, 14, LIGHTGRAY);
    DrawText(std::to_string(state.linesCleared()).c_str(), originX, y + 18, 22, RAYWHITE);

    y += 58;
    DrawText("LEVEL", originX, y, 14, LIGHTGRAY);
    DrawText(std::to_string(state.level()).c_str(), originX, y + 18, 22, RAYWHITE);

    y += 58;
    DrawText("PIECES", originX, y, 14, LIGHTGRAY);
    DrawText(std::to_string(state.piecesLocked()).c_str(), originX, y + 18, 22, RAYWHITE);

    y += 58;
    DrawText("LAST", originX, y, 14, LIGHTGRAY);
    DrawText(spinTypeText(state.lastLockResult().spinType), originX, y + 18, 16, RAYWHITE);
}

} // namespace tetris::render
