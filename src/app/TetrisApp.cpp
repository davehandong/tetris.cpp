#include "TetrisApp.h"

#include "GameConfig.h"
#include "raylib.h"

namespace tetris::app {

namespace {

void applyHorizontalMove(core::GameState& state, HorizontalMoveStep step)
{
    if (step == HorizontalMoveStep::Left) {
        state.moveLeft();
        return;
    }

    if (step == HorizontalMoveStep::Right) {
        state.moveRight();
    }
}

} // namespace

TetrisApp::TetrisApp()
    : horizontalMoveRepeater_(
        config::HorizontalMoveRepeatDelaySeconds,
        config::HorizontalMoveRepeatIntervalSeconds)
{
}

void TetrisApp::run()
{
    InitWindow(config::WindowWidth, config::WindowHeight, config::WindowTitle);
    SetTargetFPS(60);

    while (!WindowShouldClose() && !shouldQuit_) {
        update(input_.pollState());
        renderer_.draw(state_, showNextPreview_, paused_);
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
        horizontalMoveRepeater_.reset();
        paused_ = false;
        dropAccumulatorSeconds_ = 0.0F;
    }

    if (inputState.toggleNextPreviewPressed) {
        showNextPreview_ = !showNextPreview_;
    }

    if (state_.phase() == core::GamePhase::GameOver) {
        return;
    }

    if (inputState.pausePressed) {
        paused_ = !paused_;
        horizontalMoveRepeater_.reset();
        dropAccumulatorSeconds_ = 0.0F;
    }

    if (paused_) {
        return;
    }

    const float frameTime = GetFrameTime();

    if (state_.phase() == core::GamePhase::LineClearing) {
        state_.update(frameTime);
        dropAccumulatorSeconds_ = 0.0F;
        return;
    }

    applyHorizontalMove(state_, horizontalMoveRepeater_.update(inputState, frameTime));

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

    dropAccumulatorSeconds_ += frameTime;

    const float dropInterval = inputState.softDropHeld
        ? config::SoftDropIntervalSeconds
        : state_.gravityDropIntervalSeconds();

    if (dropAccumulatorSeconds_ >= dropInterval) {
        state_.softDrop();
        dropAccumulatorSeconds_ = 0.0F;
    }

    state_.update(frameTime);
}

} // namespace tetris::app
