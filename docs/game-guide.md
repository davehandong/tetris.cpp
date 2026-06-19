# tetris.cpp Game Guide

## Overview

`tetris.cpp` is a desktop Tetris game built with C++20, CMake, and raylib. The game currently implements modern Tetris-style movement basics, SRS wall kicks, T-spin detection, line clear delay, lock delay, level-based gravity, score tracking, pause, game over, next-piece preview, gameplay sound effects, and a right-side stats panel.

## Controls

| Action | Key |
| --- | --- |
| Move left | Left Arrow / A |
| Move right | Right Arrow / D |
| Soft drop | Down Arrow / S |
| Hard drop | Up Arrow / W |
| Rotate counter-clockwise | J |
| Rotate clockwise | K |
| Toggle next-piece preview | N |
| Toggle mute | M |
| Pause / resume | Space / P |
| Restart | R |
| Quit | Esc |

Horizontal movement supports both tap-to-move and hold-to-repeat. Holding left or right moves once immediately, waits for the configured repeat delay, then continues moving at the configured repeat interval until released.

## Gameplay Rules

### Pieces

The game uses the seven standard tetrominoes:

- I
- O
- T
- S
- Z
- J
- L

Normal gameplay uses a `7-bag` generator. Each bag contains exactly one of each tetromino, shuffled randomly. After all seven pieces are used, a new shuffled bag is generated. This avoids long droughts and excessive repeats.

Weighted random generation is still available internally through `PieceGenerator` constructors that accept weights. This is mainly useful for tests and custom/debug scenarios.

### Movement And Rotation

Pieces can move left, right, soft drop, hard drop, and rotate in both directions.

Rotation uses SRS-style wall kicks:

- J, L, S, T, and Z share the standard JLSTZ kick table.
- I uses its own SRS kick table.
- O does not need offset kicks.

This allows pieces to rotate near walls, stacks, and the floor when a valid kicked position exists.

Successful movement, rotation, soft drop, hard drop, and line clear events play short sound effects. Background music plays on a loop, and M toggles all game audio. The sounds and music come from Kenney audio packs under Creative Commons CC0; license notes are recorded in `assets/audio/LICENSES.md`.

### Lock Delay

When a piece touches the floor or stack, it does not lock immediately. The game gives a short lock delay so the player can still move or rotate the piece.

Successful grounded movement or rotation can reset the lock delay, up to a configured maximum reset count. After the lock delay expires, the piece locks into the board.

### Line Clear Delay

When one or more full lines are formed, the game enters a short line-clearing phase. During this delay:

- The clearing row flashes.
- The active piece is hidden.
- Normal gameplay input and gravity are paused.

After the delay, the line is removed, blocks above it fall, and the next piece spawns.

### T-spin Detection

T-spin detection happens when a T piece locks.

A lock is eligible for T-spin only if:

- The locked piece is a T.
- The last successful action before lock was a rotation.
- At least 3 of the 4 T-corner cells are occupied by the board, the wall, the floor, or existing blocks.

The game distinguishes:

- `TSpin`
- `TSpinMini`
- `None`

This result is shown in the right-side stats panel under `LAST`.

### Scoring

Scores are multiplied by the current level.

| Action | Base Score |
| --- | ---: |
| Single | 100 |
| Double | 300 |
| Triple | 500 |
| Tetris | 800 |
| Mini T-spin, no line clear | 100 |
| Mini T-spin Single | 200 |
| T-spin, no line clear | 400 |
| T-spin Single | 800 |
| T-spin Double | 1200 |
| T-spin Triple | 1600 |

Back-to-back, combo, perfect clear, and soft/hard drop bonus scoring are not implemented yet.

### Level And Gravity

The game starts at level 1.

Every 10 cleared lines increases the level by 1, up to level 10. Gravity speed is capped at level 10.

| Level | Natural Drop Interval |
| ---: | ---: |
| 1 | 0.60s |
| 2 | 0.52s |
| 3 | 0.44s |
| 4 | 0.36s |
| 5 | 0.30s |
| 6 | 0.24s |
| 7 | 0.19s |
| 8 | 0.15s |
| 9 | 0.11s |
| 10 | 0.08s |

Soft drop remains fixed at `0.05s`.

### Pause

Press Space or P to pause and resume.

While paused:

- The left game board is hidden.
- A pause message is shown.
- Gravity, movement, rotation, line clear delay, and lock delay stop.
- The right-side stats panel remains visible.
- Restart and quit still work.

### Game Over

The game enters Game Over when a new piece cannot spawn at the starting position.

While game over:

- Gameplay no longer advances.
- Next piece, score, level, and stats stop changing.
- The left game board shows a `GAME OVER` message.
- Press R to restart.
- Press Esc to quit.

## Screen Layout

The window is split into two areas:

- Left: 10x20 game board.
- Right: information panel.

The right panel currently shows:

- Next-piece preview and ON/OFF state.
- Score.
- Lines cleared.
- Level.
- Pieces locked.
- Last spin result.

## Source Structure

```text
src/
  app/
    main.cpp
    TetrisApp.h/.cpp
    HorizontalMoveRepeater.h/.cpp

  config/
    GameConfig.h

  core/
    Board.h/.cpp
    GameState.h/.cpp
    PieceGenerator.h/.cpp
    Tetromino.h/.cpp

  input/
    InputState.h
    InputMapper.h/.cpp
    RaylibInput.h/.cpp

  render/
    RaylibRenderer.h/.cpp

tests/
  core_game_tests.cpp
  horizontal_movement_tests.cpp
  input_mapping_tests.cpp
```

### `src/app`

Application-level orchestration.

- `main.cpp` starts the app.
- `TetrisApp` owns the game state, input provider, renderer, pause state, next-preview toggle state, and frame update loop.
- `HorizontalMoveRepeater` implements DAS/ARR-style held horizontal movement.

Pause and game-over input gating live here because they are application flow concerns.

### `src/config`

Compile-time configuration.

`GameConfig.h` contains board dimensions, window size, input timings, lock delay, line clear delay, level speed table, and tetromino weight defaults.

Most values currently require recompilation after editing.

### `src/core`

Game rules and state.

- `Board` stores occupied board cells.
- `Tetromino` defines tetromino type, position, rotation, and occupied cells.
- `PieceGenerator` generates pieces. Default mode is 7-bag; weighted mode remains available for tests/custom scenarios.
- `GameState` owns the board, active piece, next piece, phase, scoring, level, lock delay, line clear delay, SRS wall kicks, T-spin detection, and game-over detection.

Core code does not depend on raylib.

### `src/input`

Input abstraction.

- `RaylibInput` reads real keyboard state through raylib.
- `InputMapper` maps raw key snapshots to semantic game input.
- `InputState` is the app-facing input structure.

This makes input behavior testable without opening a game window.

### `src/render`

Rendering code.

`RaylibRenderer` draws:

- Board cells.
- Active piece.
- Grid.
- Pause overlay.
- Game-over overlay.
- Right-side next-piece preview and stats panel.

Rendering depends on raylib and reads from `GameState`.

### `tests`

Simple executable-based tests using `assert`.

- `core_game_tests.cpp` covers piece generation, movement, rotation, wall kicks, lock delay, line clear delay, scoring, level speed, T-spin detection, and game over.
- `horizontal_movement_tests.cpp` covers held left/right movement behavior.
- `input_mapping_tests.cpp` covers keyboard-to-input mapping.

## Build And Run

Install a C++20 compiler and CMake.

On Windows with Visual Studio 2022:

```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\src\app\Debug\tetris.exe
```

Run tests:

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

## Current Limitations

The game is playable, but not yet a full release-quality game. Important missing features include:

- Hold piece.
- Ghost piece.
- Back-to-back scoring.
- Combo scoring.
- Perfect clear scoring.
- Soft drop and hard drop bonus scoring.
- High score persistence.
- Start menu and final score screen.
- Sound effects and music.
- Piece-specific colors.
- Config file or settings menu.
- Packaging scripts for distribution.
