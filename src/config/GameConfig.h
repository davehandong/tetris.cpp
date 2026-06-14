#pragma once

namespace tetris::config {

constexpr int BoardWidth = 10;
constexpr int BoardHeight = 20;
constexpr int CellSize = 30;

constexpr int WindowWidth = BoardWidth * CellSize;
constexpr int WindowHeight = BoardHeight * CellSize;

constexpr float NormalDropIntervalSeconds = 0.6F;
constexpr float SoftDropIntervalSeconds = 0.05F;

constexpr const char* WindowTitle = "tetris.cpp";

} // namespace tetris::config
