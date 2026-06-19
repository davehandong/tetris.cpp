#include "TetrisApp.h"

#include "GameConfig.h"
#include "raylib.h"

#include <memory>

namespace tetris::app {

namespace {

bool applyHorizontalMove(core::GameState& state, HorizontalMoveStep step)
{
    if (step == HorizontalMoveStep::Left) {
        return state.moveLeft();
    }

    if (step == HorizontalMoveStep::Right) {
        return state.moveRight();
    }

    return false;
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
    audio_ = std::make_unique<AudioPlayer>();
    SetTargetFPS(60);

    while (!WindowShouldClose() && !shouldQuit_) {
        update(input_.pollState());
        audio_->updateMusic(
            flow_.mode() == GameFlowMode::Playing
            && state_.phase() != core::GamePhase::GameOver);
        renderer_.draw(state_, showNextPreview_, flow_.mode());
    }

    audio_.reset();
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
        dropAccumulatorSeconds_ = 0.0F;
    }

    if (inputState.toggleNextPreviewPressed) {
        showNextPreview_ = !showNextPreview_;
    }

    if (inputState.toggleMutePressed) {
        audio_->toggleMute();
    }

    flow_.update(inputState);

    if (state_.phase() == core::GamePhase::GameOver) {
        return;
    }

    if (!flow_.isStarted() || flow_.isPaused()) {
        horizontalMoveRepeater_.reset();
        dropAccumulatorSeconds_ = 0.0F;
        return;
    }

    const float frameTime = GetFrameTime();

    if (state_.phase() == core::GamePhase::LineClearing) {
        updateStateAndPlayLineClear(frameTime);
        dropAccumulatorSeconds_ = 0.0F;
        return;
    }

    if (applyHorizontalMove(state_, horizontalMoveRepeater_.update(inputState, frameTime))) {
        audio_->playMove();
    }

    if (inputState.rotateCounterClockwisePressed) {
        if (state_.rotateCounterClockwise()) {
            audio_->playRotate();
        }
    }

    if (inputState.rotateClockwisePressed) {
        if (state_.rotateClockwise()) {
            audio_->playRotate();
        }
    }

    if (inputState.hardDropPressed) {
        const auto phaseBefore = state_.phase();
        state_.hardDrop();
        audio_->playHardDrop();
        if (phaseBefore != core::GamePhase::LineClearing && state_.phase() == core::GamePhase::LineClearing) {
            audio_->playLineClear();
        }
        dropAccumulatorSeconds_ = 0.0F;
        return;
    }

    dropAccumulatorSeconds_ += frameTime;

    const float dropInterval = inputState.softDropHeld
        ? config::SoftDropIntervalSeconds
        : state_.gravityDropIntervalSeconds();

    if (dropAccumulatorSeconds_ >= dropInterval) {
        if (state_.softDrop() && inputState.softDropHeld) {
            audio_->playSoftDrop();
        }
        dropAccumulatorSeconds_ = 0.0F;
    }

    updateStateAndPlayLineClear(frameTime);
}

void TetrisApp::updateStateAndPlayLineClear(float deltaSeconds)
{
    const auto phaseBefore = state_.phase();
    state_.update(deltaSeconds);

    if (phaseBefore != core::GamePhase::LineClearing && state_.phase() == core::GamePhase::LineClearing) {
        audio_->playLineClear();
    }
}

} // namespace tetris::app
