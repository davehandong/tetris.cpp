#pragma once

namespace tetris::config {

constexpr int BoardWidth = 10;
constexpr int BoardHeight = 20;
constexpr int CellSize = 30;

constexpr int WindowWidth = BoardWidth * CellSize;
constexpr int WindowHeight = BoardHeight * CellSize;

constexpr const char* WindowTitle = "tetris.cpp";

} // namespace tetris::config
