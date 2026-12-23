# Contributing

How we work together on this project.

## Who owns what

| Member | Area | Files |
|---|---|---|
| 1 | Game engine | `src/game` |
| 2 | Pathfinding | `src/pathfinding` |
| 3 | AI | `src/ai`, except `AlphaBeta` |
| 4 | AI optimization and experiments | `src/ai/AlphaBeta`, `src/experiments` |
| 5 | User interface | `src/ui`, `src/main.cpp` |

The header files are the agreement between us. Other members call your functions, so tell the team before you change a name, a parameter or a return value.

Each unfinished function has a `TODO` with its owner and a placeholder so that the project compiles. Delete both when you write the real code.

## Git workflow

1. Update `main`, then create a branch for one piece of work:
   ```
   git switch main
   git pull
   git switch -c gui-board
   ```
2. Commit each time something works. Make sure the project builds first.
3. Push the branch and open a pull request into `main`.
4. Merge after another member has reviewed it.

Do not push directly to `main`. Commit your own work from your own account, because commits from every member are graded.

## Commit messages

Start with a verb and say what the commit does, in one short line:

- Good: `Add wall preview on hover`
- Good: `Fix diagonal move at the board edge`
- Avoid: `update`, `fixes`, `final version`

## Code style

| Item | Style | Example |
|---|---|---|
| Types and files | PascalCase | `GameState` |
| Functions and variables | camelCase | `canPlaceWall` |
| Constants | `k` prefix | `kBoardSize` |
| Private members | trailing underscore | `walls_` |

- Indent with 4 spaces and keep lines within 80 characters.
- Include project headers by their path from `src`, such as `#include "game/Board.h"`.
- Never use raylib in `src/game`, `src/pathfinding`, `src/ai` or `src/experiments`.
- Add every new `.cpp` file to `CMakeLists.txt`.

## Comments

- **Headers explain what a function does.** Document public functions and types in Doxygen style, with `@brief`, `@param` and `@return`. One `@brief` line is enough when the rest is obvious.
- **Source files explain why, not what.** Comment on a decision that the code cannot show, not on what each line does.
- **No filler.** Choose clear names first, and comment only when it adds something.
- **No leftovers.** Remove finished `TODO`s and unused code instead of commenting them out.
