# tetris.cpp

A small cross-platform Tetris project built with CMake, C++20, and raylib.

## Build

Install a C++20 compiler first:

- Windows: Visual Studio 2022 with the "Desktop development with C++" workload
- macOS: Xcode Command Line Tools
- Linux: GCC or Clang, plus CMake

Initialize third-party dependencies:

```powershell
git submodule update --init --recursive
```

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

## Run

With the Visual Studio generator on Windows:

```powershell
.\build\src\app\Debug\tetris.exe
```

With single-config generators such as Ninja:

```powershell
.\build\src\app\tetris.exe
```
