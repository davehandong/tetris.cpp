#pragma once

#include "GameState.h"

namespace tetris::render {

class RaylibRenderer {
public:
    void draw(const core::GameState& state) const;

private:
    void drawBoard(const core::GameState& state) const;
    void drawActivePiece(const core::GameState& state) const;
    void drawGrid() const;
};

} // namespace tetris::render
