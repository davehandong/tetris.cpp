#include "HorizontalMoveRepeater.h"

namespace tetris::app {

HorizontalMoveRepeater::HorizontalMoveRepeater(float initialDelaySeconds, float repeatIntervalSeconds)
    : initialDelaySeconds_(initialDelaySeconds)
    , repeatIntervalSeconds_(repeatIntervalSeconds)
{
}

HorizontalMoveStep HorizontalMoveRepeater::update(const input::InputState& inputState, float deltaSeconds)
{
    const auto direction = requestedDirection(inputState);

    if (direction == Direction::None) {
        reset();
        return HorizontalMoveStep::None;
    }

    if (direction != activeDirection_) {
        activeDirection_ = direction;
        elapsedSeconds_ = 0.0F;
        repeating_ = false;
    }

    if ((direction == Direction::Left && inputState.moveLeftPressed)
        || (direction == Direction::Right && inputState.moveRightPressed)) {
        elapsedSeconds_ = 0.0F;
        repeating_ = false;
        return toStep(direction);
    }

    elapsedSeconds_ += deltaSeconds;
    const float threshold = repeating_ ? repeatIntervalSeconds_ : initialDelaySeconds_;

    if (elapsedSeconds_ < threshold) {
        return HorizontalMoveStep::None;
    }

    elapsedSeconds_ -= threshold;
    repeating_ = true;
    return toStep(direction);
}

void HorizontalMoveRepeater::reset()
{
    activeDirection_ = Direction::None;
    elapsedSeconds_ = 0.0F;
    repeating_ = false;
}

HorizontalMoveRepeater::Direction HorizontalMoveRepeater::requestedDirection(
    const input::InputState& inputState) const
{
    if (inputState.moveLeftHeld && !inputState.moveRightHeld) {
        return Direction::Left;
    }

    if (inputState.moveRightHeld && !inputState.moveLeftHeld) {
        return Direction::Right;
    }

    if (inputState.moveLeftPressed) {
        return Direction::Left;
    }

    if (inputState.moveRightPressed) {
        return Direction::Right;
    }

    return Direction::None;
}

HorizontalMoveStep HorizontalMoveRepeater::toStep(Direction direction)
{
    if (direction == Direction::Left) {
        return HorizontalMoveStep::Left;
    }

    if (direction == Direction::Right) {
        return HorizontalMoveStep::Right;
    }

    return HorizontalMoveStep::None;
}

} // namespace tetris::app
