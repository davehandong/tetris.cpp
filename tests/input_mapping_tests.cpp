#include "InputMapper.h"

#include <cassert>

using tetris::input::KeySnapshot;
using tetris::input::mapKeySnapshotToInputState;

int main()
{
    {
        KeySnapshot keys{};
        keys.leftPressed = true;
        keys.leftHeld = true;
        keys.dHeld = true;

        const auto state = mapKeySnapshotToInputState(keys);

        assert(state.moveLeftPressed);
        assert(state.moveLeftHeld);
        assert(!state.moveRightPressed);
        assert(state.moveRightHeld);
    }

    {
        KeySnapshot keys{};
        keys.upPressed = true;

        const auto state = mapKeySnapshotToInputState(keys);

        assert(state.hardDropPressed);
        assert(!state.softDropHeld);
    }

    {
        KeySnapshot keys{};
        keys.wPressed = true;

        const auto state = mapKeySnapshotToInputState(keys);

        assert(state.hardDropPressed);
        assert(!state.softDropHeld);
    }

    {
        KeySnapshot keys{};
        keys.downHeld = true;

        const auto state = mapKeySnapshotToInputState(keys);

        assert(!state.hardDropPressed);
        assert(state.softDropHeld);
    }

    {
        KeySnapshot keys{};
        keys.sHeld = true;

        const auto state = mapKeySnapshotToInputState(keys);

        assert(!state.hardDropPressed);
        assert(state.softDropHeld);
    }

    {
        KeySnapshot keys{};
        keys.jPressed = true;
        keys.kPressed = true;

        const auto state = mapKeySnapshotToInputState(keys);

        assert(state.rotateCounterClockwisePressed);
        assert(state.rotateClockwisePressed);
    }

    {
        KeySnapshot keys{};
        keys.nPressed = true;

        const auto state = mapKeySnapshotToInputState(keys);

        assert(state.toggleNextPreviewPressed);
    }

    {
        KeySnapshot keys{};
        keys.mPressed = true;

        const auto state = mapKeySnapshotToInputState(keys);

        assert(state.toggleMutePressed);
    }

    {
        KeySnapshot keys{};
        keys.spacePressed = true;

        const auto state = mapKeySnapshotToInputState(keys);

        assert(state.pausePressed);
    }

    return 0;
}
