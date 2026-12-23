# quoridor-ai

Quoridor board game implementation using C++ and raylib with classical AI algorithms.

Two players race to reach the opposite side of a 9x9 board. On each turn, a player either moves their pawn or places a wall to slow the opponent down, but a wall may never block the last path to a goal. Play against another person on the same computer, or against the computer at three levels.

| Level | Algorithm |
|---|---|
| Easy | Random or greedy move |
| Medium | Minimax with a fixed depth |
| Hard | Minimax with alpha-beta pruning and iterative deepening, up to 2 seconds per move |

## Build and run

You need Git, CMake 3.16 or newer, and a C++17 compiler. The first build needs an internet connection, because it downloads raylib.

**Install the tools**

- **macOS:** `xcode-select --install`, then `brew install cmake`
- **Windows:** [Visual Studio](https://visualstudio.microsoft.com/) with the "Desktop development with C++" workload, which includes CMake
- **Ubuntu/Debian:** `sudo apt install build-essential git cmake libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev`

**Build**

```
cmake -S . -B build
cmake --build build --config Release
```

**Run**

- macOS and Linux: `./build/quoridor`
- Windows with Visual Studio: `build\Release\quoridor.exe`

## Project structure

| Folder | Contents |
|---|---|
| `src/game` | Board, walls, moves and the rules of the game |
| `src/pathfinding` | Breadth-first search and the path rule |
| `src/ai` | The computer players and the evaluation function |
| `src/experiments` | Tournaments and performance measurements |
| `src/ui` | Menu, board drawing and mouse input |

The game, pathfinding, AI and experiment code does not depend on raylib. Only `src/ui` and `src/main.cpp` use it.

## Controls

_To be added._

## Screenshots

_To be added._

## Demo video

_To be added._

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).
