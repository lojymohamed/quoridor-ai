# Quoridor Desktop

Quoridor board game implementation using C++ and raylib with classical AI algorithms.

Two players race to reach the opposite side of a 9x9 board. On each turn, a player either moves their pawn or places a wall to slow the opponent down, but a wall may never block the last path to a goal. Play against another person on the same computer, or against the computer at three levels.

| Level | Algorithm |
|---|---|
| Easy | Greedy move along the shortest path to the goal |
| Medium | Minimax with a fixed depth of 3 |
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

The AI experiments run in the terminal, without a window: `./build/experiments`, or `build\Release\experiments.exe` on Windows.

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

The game is played with a mouse or touchpad.

| Action | How |
|---|---|
| Move your pawn | Click one of the framed squares |
| Place a wall | Point at a gap between squares, then click. The preview is green if the wall is allowed and red if it is not |
| Save and leave | **Save and exit** in the side panel |
| Start again | **Reset game** |
| Go back to the menu | **Main menu**. The game asks whether to save first |
| Quit | Close the window or press `Esc` |

Blue starts at the bottom and pink at the top. To win, reach the row in your opponent's color. Against the computer, you play blue and move first.

### Saved games

Up to three unfinished games can be saved. Continue or delete them from **Load game** in the main menu. Loading a game and saving it again uses the same slot, and a saved game is removed once it is finished. The files are stored next to the program, so deleting the `build` folder deletes them too.

## Screenshots

| Main menu | During a game |
|---|---|
| ![Main menu with the mode and difficulty buttons](docs/screenshots/menu.png) | ![Board with walls, framed legal moves and a wall preview](docs/screenshots/game.png) |

| End of a game | Saved games |
|---|---|
| ![Banner announcing the winner](docs/screenshots/winner.png) | ![List of saved games](docs/screenshots/load-game.png) |

## Demo video

[**Click Here**](https://drive.google.com/file/d/15_KUKk-5oW-7v4IL_NCagK_hVjkrR0-w/view?usp=drive_link).

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).
