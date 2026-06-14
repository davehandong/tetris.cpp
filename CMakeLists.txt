cmake_minimum_required(VERSION 3.20)

project(tetris_cpp
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

set(RAYLIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/raylib)

if(NOT EXISTS ${RAYLIB_DIR}/CMakeLists.txt)
    message(FATAL_ERROR
        "raylib submodule is missing. Run:\n"
        "  git submodule update --init --recursive\n"
    )
endif()

add_subdirectory(${RAYLIB_DIR})

enable_testing()

add_subdirectory(src)
add_subdirectory(tests)
