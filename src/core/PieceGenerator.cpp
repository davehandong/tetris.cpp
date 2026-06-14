#include "PieceGenerator.h"

#include "GameConfig.h"

#include <algorithm>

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
    : PieceGenerator(config::TetrominoSpawnWeights)
{
}

PieceGenerator::PieceGenerator(std::array<int, 7> weights)
    : weights_(sanitizeWeights(weights))
    , rng_(std::random_device{}())
{
}

PieceGenerator::PieceGenerator(std::array<int, 7> weights, unsigned int seed)
    : weights_(sanitizeWeights(weights))
    , rng_(seed)
{
}

TetrominoType PieceGenerator::next()
{
    std::discrete_distribution<int> distribution(weights_.begin(), weights_.end());
    return static_cast<TetrominoType>(distribution(rng_));
}

} // namespace tetris::core
