#pragma once

#include "AudioPlayer.h"
#include "GameFlowController.h"
#include "GameState.h"
#include "HorizontalMoveRepeater.h"
#include "RaylibInput.h"
#include "RaylibRenderer.h"

namespace tetris::app {

class TetrisApp {
public:
    TetrisApp();

    void run();

private:
    core::GameState state_;
    input::RaylibInput input_;
    render::RaylibRenderer renderer_;
    HorizontalMoveRepeater horizontalMoveRepeater_;
    GameFlowController flow_;
    AudioPlayer audio_;
    bool shouldQuit_{false};
    bool showNextPreview_{true};
    float dropAccumulatorSeconds_{0.0F};

    void update(const input::InputState& inputState);
    void updateStateAndPlayLineClear(float deltaSeconds);
};

} // namespace tetris::app
