#include "PieceGenerator.h"

#include "GameConfig.h"

#include <algorithm>
#include <random>

namespace tetris::core {

namespace {

[[nodiscard]] std::array<int, 7> sanitizeWeights(std::array<int, 7> weights)
{
    for (auto& weight : weights) {
        weight = std::max(weight, 0);
    }

    const bool hasPositiveWeight = std::any_of(
        weights.begin(),
        weights.end(),
        [](int weight) { return weight > 0; });

    if (!hasPositiveWeight) {
        weights.fill(1);
    }

    return weights;
}

} // namespace

PieceGenerator::PieceGenerator()
    : PieceGenerator(std::random_device{}())
{
}

PieceGenerator::PieceGenerator(unsigned int seed)
    : rng_(seed)
{
}

PieceGenerator::PieceGenerator(std::array<int, 7> weights)
    : weights_(sanitizeWeights(weights))
    , rng_(std::random_device{}())
{
    mode_ = Mode::Weighted;
}

PieceGenerator::PieceGenerator(std::array<int, 7> weights, unsigned int seed)
    : weights_(sanitizeWeights(weights))
    , rng_(seed)
{
    mode_ = Mode::Weighted;
}

TetrominoType PieceGenerator::next()
{
    if (mode_ == Mode::SevenBag) {
        if (bagIndex_ >= static_cast<int>(bag_.size())) {
            refillBag();
        }

        return bag_[bagIndex_++];
    }

    std::discrete_distribution<int> distribution(weights_.begin(), weights_.end());
    return static_cast<TetrominoType>(distribution(rng_));
}

void PieceGenerator::refillBag()
{
    bag_ = std::array<TetrominoType, 7>{{
        TetrominoType::I,
        TetrominoType::O,
        TetrominoType::T,
        TetrominoType::S,
        TetrominoType::Z,
        TetrominoType::J,
        TetrominoType::L,
    }};
    std::shuffle(bag_.begin(), bag_.end(), rng_);
    bagIndex_ = 0;
}

} // namespace tetris::core
