#pragma once

#include "Tetromino.h"

#include <array>
#include <random>

namespace tetris::core {

class PieceGenerator {
public:
    PieceGenerator();
    explicit PieceGenerator(unsigned int seed);
    explicit PieceGenerator(std::array<int, 7> weights);
    PieceGenerator(std::array<int, 7> weights, unsigned int seed);

    [[nodiscard]] TetrominoType next();

private:
    enum class Mode {
        SevenBag,
        Weighted
    };

    Mode mode_{Mode::SevenBag};
    std::array<int, 7> weights_{};
    std::array<TetrominoType, 7> bag_{};
    int bagIndex_{7};
    std::mt19937 rng_;

    void refillBag();
};

} // namespace tetris::core
