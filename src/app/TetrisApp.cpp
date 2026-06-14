#include "TetrisApp.h"

#include "GameConfig.h"
#include "raylib.h"

namespace tetris::app {

void TetrisApp::run()
{
    InitWindow(config::WindowWidth, config::WindowHeight, config::WindowTitle);
    SetTargetFPS(60);

    while (!WindowShouldClose() && !shouldQuit_) {
        update(input_.pollState());
        renderer_.draw(state_);
    }

    CloseWindow();
}

void TetrisApp::update(const input::InputState& inputState)
{
    if (inputState.quitPressed) {
        shouldQuit_ = true;
        return;
    }

    if (inputState.restartPressed) {
        state_.reset();
    }

    if (inputState.moveLeftPressed) {
        state_.moveLeft();
    }

    if (inputState.moveRightPressed) {
        state_.moveRight();
    }

    if (inputState.rotateCounterClockwisePressed) {
        state_.rotateCounterClockwise();
    }

    if (inputState.rotateClockwisePressed) {
        state_.rotateClockwise();
    }

    if (inputState.hardDropPressed) {
        state_.hardDrop();
        dropAccumulatorSeconds_ = 0.0F;
        return;
    }

    dropAccumulatorSeconds_ += GetFrameTime();

    const float dropInterval = inputState.softDropHeld
        ? config::SoftDropIntervalSeconds
        : config::NormalDropIntervalSeconds;

    if (dropAccumulatorSeconds_ >= dropInterval) {
        state_.softDrop();
        dropAccumulatorSeconds_ = 0.0F;
    }
}

} // namespace tetris::app
