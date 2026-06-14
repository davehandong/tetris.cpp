#include "GameFlowController.h"

#include "InputState.h"

#include <cassert>

using tetris::app::GameFlowController;
using tetris::app::GameFlowMode;
using tetris::input::InputState;

int main()
{
    {
        GameFlowController flow;

        assert(flow.mode() == GameFlowMode::StartScreen);
        assert(!flow.isStarted());
        assert(!flow.isPaused());
    }

    {
        GameFlowController flow;
        InputState input{};
        input.pausePressed = true;

        flow.update(input);

        assert(flow.mode() == GameFlowMode::Playing);
        assert(flow.isStarted());
        assert(!flow.isPaused());
    }

    {
        GameFlowController flow;
        InputState input{};
        input.pausePressed = true;
        flow.update(input);

        input = InputState{};
        input.pausePressed = true;
        flow.update(input);

        assert(flow.mode() == GameFlowMode::Paused);
        assert(flow.isStarted());
        assert(flow.isPaused());

        flow.update(input);

        assert(flow.mode() == GameFlowMode::Playing);
        assert(!flow.isPaused());
    }

    {
        GameFlowController flow;
        InputState input{};
        input.pausePressed = true;
        flow.update(input);

        input = InputState{};
        input.restartPressed = true;
        flow.update(input);

        assert(flow.mode() == GameFlowMode::StartScreen);
        assert(!flow.isStarted());
        assert(!flow.isPaused());
    }

    return 0;
}
