#pragma once

#include "InputState.h"

namespace tetris::app {

enum class HorizontalMoveStep {
    None,
    Left,
    Right
};

class HorizontalMoveRepeater {
public:
    HorizontalMoveRepeater(float initialDelaySeconds, float repeatIntervalSeconds);

    [[nodiscard]] HorizontalMoveStep update(const input::InputState& inputState, float deltaSeconds);
    void reset();

private:
    enum class Direction {
        None,
        Left,
        Right
    };

    float initialDelaySeconds_{0.0F};
    float repeatIntervalSeconds_{0.0F};
    Direction activeDirection_{Direction::None};
    float elapsedSeconds_{0.0F};
    bool repeating_{false};

    [[nodiscard]] Direction requestedDirection(const input::InputState& inputState) const;
    [[nodiscard]] static HorizontalMoveStep toStep(Direction direction);
};

} // namespace tetris::app
