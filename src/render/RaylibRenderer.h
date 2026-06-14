#pragma once

#include "GameState.h"

namespace tetris::render {

class RaylibRenderer {
public:
    void draw(const core::GameState& state, bool showNextPreview, bool paused) const;

private:
    void drawBoard(const core::GameState& state) const;
    void drawActivePiece(const core::GameState& state) const;
    void drawGrid() const;
    void drawPauseOverlay() const;
    void drawGameOverOverlay() const;
    void drawSidePanel(const core::GameState& state, bool showNextPreview) const;
    void drawNextPiecePreview(core::TetrominoType type, int originX, int originY) const;
    void drawStats(const core::GameState& state, int originX, int originY) const;
};

} // namespace tetris::render
