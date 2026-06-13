#include "TetrisApp.h"

#include "GameConfig.h"
#include "raylib.h"

namespace tetris::app {

void TetrisApp::run()
{
    InitWindow(config::WindowWidth, config::WindowHeight, config::WindowTitle);
    SetTargetFPS(60);

    while (!WindowShouldClose() && !shouldQuit_) {
        handleAction(input_.pollAction());
        renderer_.draw(state_);
    }

    CloseWindow();
}

void TetrisApp::handleAction(input::GameAction action)
{
    if (action == input::GameAction::Quit) {
        shouldQuit_ = true;
    }
}

} // namespace tetris::app
