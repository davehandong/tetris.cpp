#pragma once

#include "InputState.h"

namespace tetris::app {

enum class GameFlowMode {
    StartScreen,
    Playing,
    Paused
};

class GameFlowController {
public:
    [[nodiscard]] GameFlowMode mode() const;
    [[nodiscard]] bool isStarted() const;
    [[nodiscard]] bool isPaused() const;

    void update(const input::InputState& inputState);
    void returnToStartScreen();

private:
    GameFlowMode mode_{GameFlowMode::StartScreen};
};

} // namespace tetris::app
