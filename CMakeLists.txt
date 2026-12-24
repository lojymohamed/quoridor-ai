cmake_minimum_required(VERSION 3.16)
project(quoridor LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# An unoptimized AI searches far fewer moves, so build in Release by default.
get_property(is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT is_multi_config AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# raylib is downloaded on the first build, so nobody has to install it. The
# version is fixed so that the whole team builds with the same one.
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

find_package(Threads REQUIRED)

# Game logic and AI. This library does not link to raylib, which keeps it
# separate from the user interface and lets the experiments run without a
# window.
add_library(quoridor_core STATIC
    src/game/Board.cpp
    src/game/GameRules.cpp
    src/game/GameState.cpp
    src/game/Player.cpp
    src/game/Wall.cpp
    src/pathfinding/BFS.cpp
    src/pathfinding/PathFinder.cpp
    src/ai/AIPlayer.cpp
    src/ai/AlphaBeta.cpp
    src/ai/Evaluation.cpp
    src/ai/GreedyAI.cpp
    src/ai/Minimax.cpp
    src/ai/RandomAI.cpp
    src/experiments/Benchmark.cpp
    src/experiments/Statistics.cpp
    src/experiments/Tournament.cpp
)
target_include_directories(quoridor_core PUBLIC src)

# The game itself.
add_executable(quoridor
    src/main.cpp
    src/ui/BoardRenderer.cpp
    src/ui/GameScreen.cpp
    src/ui/GameSettings.cpp
    src/ui/InputHandler.cpp
    src/ui/Menu.cpp
    src/ui/Renderer.cpp
    src/ui/SaveDialogs.cpp
    src/ui/SaveGame.cpp
)
target_link_libraries(quoridor PRIVATE quoridor_core raylib Threads::Threads)

# Runs the AI experiments in the terminal, without opening a window.
add_executable(experiments src/experiments/main.cpp)
target_link_libraries(experiments PRIVATE quoridor_core)

# Unused parameter warnings are off because the placeholders do not use their
# parameters yet.
# TODO (everyone): turn them back on once all placeholders are replaced.
foreach(target quoridor_core quoridor experiments)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /wd4100)
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wno-unused-parameter)
    endif()
endforeach()
