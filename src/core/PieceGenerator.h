#pragma once

#include "Tetromino.h"

#include <array>
#include <random>

namespace tetris::core {

class PieceGenerator {
public:
    PieceGenerator();
    explicit PieceGenerator(std::array<int, 7> weights);
    PieceGenerator(std::array<int, 7> weights, unsigned int seed);

    [[nodiscard]] TetrominoType next();

private:
    std::array<int, 7> weights_{};
    std::mt19937 rng_;
};

} // namespace tetris::core
