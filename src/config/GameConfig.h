#pragma once

#include <array>

namespace tetris::config {

constexpr int BoardWidth = 10;
constexpr int BoardHeight = 20;
constexpr int CellSize = 30;
constexpr int SidePanelWidth = 180;
constexpr int SidePanelPadding = 18;

constexpr int BoardPixelWidth = BoardWidth * CellSize;
constexpr int WindowWidth = BoardPixelWidth + SidePanelWidth;
constexpr int WindowHeight = BoardHeight * CellSize;

constexpr float NormalDropIntervalSeconds = 0.6F;
constexpr float SoftDropIntervalSeconds = 0.05F;
constexpr int LinesPerLevel = 10;
constexpr int MaxLevel = 10;
constexpr std::array<float, MaxLevel> GravityDropIntervalsByLevel{
    0.60F,
    0.52F,
    0.44F,
    0.36F,
    0.30F,
    0.24F,
    0.19F,
    0.15F,
    0.11F,
    0.08F,
};
constexpr float HorizontalMoveRepeatDelaySeconds = 0.18F;
constexpr float HorizontalMoveRepeatIntervalSeconds = 0.06F;
constexpr float LockDelaySeconds = 0.5F;
constexpr int MaxLockDelayResets = 15;
constexpr float LineClearDelaySeconds = 0.18F;

// Weight order: I, O, T, S, Z, J, L. Larger values make a piece more likely.
constexpr std::array<int, 7> TetrominoSpawnWeights{1, 1, 1, 1, 1, 1, 1};

constexpr const char* WindowTitle = "tetris.cpp";

} // namespace tetris::config
