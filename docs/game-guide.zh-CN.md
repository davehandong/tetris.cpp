# tetris.cpp 游戏说明

## 概览

`tetris.cpp` 是一个使用 C++20、CMake 和 raylib 开发的桌面俄罗斯方块游戏。当前版本已经实现了现代俄罗斯方块的基础手感，包括 7-bag 方块生成、SRS wall kick、T-spin 判定、锁定延迟、消行动画间隔、等级速度、计分、暂停、游戏结束、下一块预览、操作音效和右侧统计面板。

## 操作方法

| 操作 | 按键 |
| --- | --- |
| 左移 | 左方向键 / A |
| 右移 | 右方向键 / D |
| 软降 | 下方向键 / S |
| 硬降 | 上方向键 / W |
| 逆时针旋转 | J |
| 顺时针旋转 | K |
| 显示/隐藏下一块预览 | N |
| 静音/取消静音 | M |
| 暂停/继续 | Space / P |
| 重新开始 | R |
| 退出 | Esc |

左右移动支持“按一下移动一格”和“按住连续移动”。按住左/右时会先立即移动一次，然后等待一段重复延迟，再按照固定间隔持续移动，松手后停止。

## 游戏规则

### 方块

游戏使用 7 种标准方块：

- I
- O
- T
- S
- Z
- J
- L

正常游戏使用 `7-bag` 生成规则。每一袋包含 7 种方块各一个，随机打乱后依次发出。当前袋子发完后，再生成并打乱下一袋。

这样可以避免长时间不出某个方块，也能减少连续重复同一种方块带来的不稳定手感。

源码中仍保留了带权重的随机生成模式，主要用于测试和自定义/调试场景。

### 移动和旋转

方块支持：

- 左移
- 右移
- 软降
- 硬降
- 顺时针旋转
- 逆时针旋转

旋转使用 SRS 风格的 wall kick：

- J、L、S、T、Z 共用一套 kick 表。
- I 方块使用单独的 kick 表。
- O 方块不需要额外偏移。

因此方块在靠墙、贴地或靠近已有堆叠时，只要存在合法的 kick 位置，就可以完成旋转。

成功移动、旋转、软降、硬降和满行消除都会播放短音效。背景音乐会循环播放，按 M 可以切换全部游戏音频的静音状态。音效和音乐来自 Kenney 音频包，授权为 Creative Commons CC0，授权说明记录在 `assets/audio/LICENSES.md`。

### 锁定延迟

当方块接触地面或已有堆叠时，不会立刻锁定。游戏会给出一段锁定延迟，让玩家还有时间移动或旋转方块。

如果方块已经触地，成功移动或旋转可以重置锁定延迟，但重置次数有上限。超过锁定延迟后，方块会正式锁进棋盘。

### 消行延迟

当形成满行时，游戏会进入短暂的消行阶段。

在这个阶段：

- 满行会闪烁。
- 当前活动方块会隐藏。
- 普通输入和自然下落暂停。

延迟结束后，满行被移除，上方方块下落，然后生成下一个方块。

### T-spin 判定

T-spin 在 T 方块锁定时判定。

满足以下条件才可能被判定为 T-spin：

- 锁定的方块是 T。
- 锁定前最后一次成功操作是旋转。
- T 方块中心周围 4 个角中，至少 3 个被墙、地面或已有方块占用。

游戏会区分：

- `TSpin`
- `TSpinMini`
- `None`

右侧统计面板中的 `LAST` 会显示最近一次锁定的 T-spin 结果。

### 计分

分数会乘以当前等级。

| 行为 | 基础分 |
| --- | ---: |
| 消 1 行 | 100 |
| 消 2 行 | 300 |
| 消 3 行 | 500 |
| 消 4 行 | 800 |
| Mini T-spin，不消行 | 100 |
| Mini T-spin Single | 200 |
| T-spin，不消行 | 400 |
| T-spin Single | 800 |
| T-spin Double | 1200 |
| T-spin Triple | 1600 |

目前还没有实现 Back-to-Back、Combo、Perfect Clear、软降奖励分和硬降奖励分。

### 等级和下落速度

游戏从等级 1 开始。

每消除 10 行，等级提升 1 级。最高等级为 10 级，速度也在 10 级封顶。

| 等级 | 自然下落间隔 |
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

软降速度固定为 `0.05s`，不随等级变化。

### 暂停

按 Space 或 P 可以暂停/继续游戏。

暂停时：

- 左侧棋盘会被隐藏。
- 显示暂停提示。
- 自然下落、移动、旋转、锁定延迟和消行延迟都会停止。
- 右侧统计面板仍然显示。
- 仍然可以重新开始或退出。

### 游戏结束

当新方块无法在出生位置生成时，游戏进入 Game Over。

游戏结束后：

- 游戏逻辑不再推进。
- 下一块、分数、等级和统计信息停止变化。
- 左侧显示 `GAME OVER` 提示。
- 按 R 可以重新开始。
- 按 Esc 可以退出。

## 界面布局

窗口分为两个区域：

- 左侧：10x20 游戏棋盘。
- 右侧：信息面板。

右侧面板当前显示：

- 下一块预览及 ON/OFF 状态。
- 分数。
- 消行数。
- 等级。
- 已锁定方块数。
- 最近一次 T-spin 结果。

## 源码结构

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

应用层逻辑。

- `main.cpp` 启动应用。
- `TetrisApp` 持有游戏状态、输入、渲染器、暂停状态、下一块预览开关和主循环。
- `HorizontalMoveRepeater` 实现左右按住连续移动。

暂停、游戏结束时的输入截断等应用流程逻辑放在这一层。

### `src/config`

编译期配置。

`GameConfig.h` 包含棋盘尺寸、窗口尺寸、输入重复时间、锁定延迟、消行延迟、等级速度表和方块生成默认配置。

目前大部分配置修改后需要重新编译。

### `src/core`

核心游戏规则和状态。

- `Board` 保存棋盘格子的占用状态。
- `Tetromino` 定义方块类型、位置、旋转和占用格子。
- `PieceGenerator` 负责生成方块。默认模式是 7-bag；带权重模式保留给测试和自定义场景。
- `GameState` 持有棋盘、当前方块、下一块、阶段、分数、等级、锁定延迟、消行延迟、SRS wall kick、T-spin 判定和 Game Over 判定。

核心层不依赖 raylib。

### `src/input`

输入抽象层。

- `RaylibInput` 通过 raylib 读取真实键盘状态。
- `InputMapper` 把原始按键快照转换成游戏语义输入。
- `InputState` 是应用层使用的输入结构。

这样可以在不打开游戏窗口的情况下测试输入映射。

### `src/render`

渲染层。

`RaylibRenderer` 负责绘制：

- 棋盘方块。
- 当前活动方块。
- 网格。
- 暂停遮罩。
- Game Over 遮罩。
- 右侧下一块预览和统计面板。

渲染层依赖 raylib，并从 `GameState` 读取显示数据。

### `tests`

基于 `assert` 的简单可执行测试。

- `core_game_tests.cpp` 覆盖方块生成、移动、旋转、wall kick、锁定延迟、消行延迟、计分、等级速度、T-spin 判定和 Game Over。
- `horizontal_movement_tests.cpp` 覆盖左右按住连续移动行为。
- `input_mapping_tests.cpp` 覆盖键盘到输入状态的映射。

## 构建和运行

需要先安装 C++20 编译器和 CMake。

Windows + Visual Studio 2022：

```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\src\app\Debug\tetris.exe
```

运行测试：

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

## 当前限制

当前游戏已经可以游玩，但距离完整发行版仍有一些功能缺口：

- Hold 方块。
- Ghost Piece 落点预览。
- Back-to-Back 计分。
- Combo 计分。
- Perfect Clear 计分。
- 软降和硬降奖励分。
- 最高分保存。
- 开始菜单和最终结算界面。
- 音效和音乐。
- 按方块类型区分颜色。
- 配置文件或设置菜单。
- 发行打包脚本。
