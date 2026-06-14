#include "HorizontalMoveRepeater.h"
#include "InputState.h"

#include <cassert>

using tetris::app::HorizontalMoveRepeater;
using tetris::app::HorizontalMoveStep;
using tetris::input::InputState;

int main()
{
    {
        HorizontalMoveRepeater repeater{0.20F, 0.05F};
        InputState input{};
        input.moveLeftPressed = true;
        input.moveLeftHeld = true;

        assert(repeater.update(input, 0.016F) == HorizontalMoveStep::Left);

        input.moveLeftPressed = false;
        assert(repeater.update(input, 0.10F) == HorizontalMoveStep::None);
        assert(repeater.update(input, 0.09F) == HorizontalMoveStep::None);
        assert(repeater.update(input, 0.01F) == HorizontalMoveStep::Left);
        assert(repeater.update(input, 0.05F) == HorizontalMoveStep::Left);
    }

    {
        HorizontalMoveRepeater repeater{0.20F, 0.05F};
        InputState input{};
        input.moveRightPressed = true;
        input.moveRightHeld = true;

        assert(repeater.update(input, 0.016F) == HorizontalMoveStep::Right);

        input.moveRightPressed = false;
        input.moveRightHeld = false;
        assert(repeater.update(input, 0.30F) == HorizontalMoveStep::None);

        input.moveRightHeld = true;
        assert(repeater.update(input, 0.19F) == HorizontalMoveStep::None);
        assert(repeater.update(input, 0.01F) == HorizontalMoveStep::Right);
    }

    return 0;
}
