#include "InputMapper.h"

#include <cassert>

using tetris::input::KeySnapshot;
using tetris::input::mapKeySnapshotToInputState;

int main()
{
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

    return 0;
}
