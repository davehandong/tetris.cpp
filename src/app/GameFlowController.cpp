#include "GameFlowController.h"

namespace tetris::app {

GameFlowMode GameFlowController::mode() const
{
    return mode_;
}

bool GameFlowController::isStarted() const
{
    return mode_ != GameFlowMode::StartScreen;
}

bool GameFlowController::isPaused() const
{
    return mode_ == GameFlowMode::Paused;
}

void GameFlowController::update(const input::InputState& inputState)
{
    if (inputState.restartPressed) {
        returnToStartScreen();
        return;
    }

    if (!inputState.pausePressed) {
        return;
    }

    if (mode_ == GameFlowMode::StartScreen) {
        mode_ = GameFlowMode::Playing;
        return;
    }

    mode_ = mode_ == GameFlowMode::Paused
        ? GameFlowMode::Playing
        : GameFlowMode::Paused;
}

void GameFlowController::returnToStartScreen()
{
    mode_ = GameFlowMode::StartScreen;
}

} // namespace tetris::app
