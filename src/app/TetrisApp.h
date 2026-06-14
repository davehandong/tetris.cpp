#pragma once

#include "GameState.h"
#include "RaylibInput.h"
#include "RaylibRenderer.h"

namespace tetris::app {

class TetrisApp {
public:
    void run();

private:
    core::GameState state_;
    input::RaylibInput input_;
    render::RaylibRenderer renderer_;
    bool shouldQuit_{false};
    float dropAccumulatorSeconds_{0.0F};

    void update(const input::InputState& inputState);
};

} // namespace tetris::app
