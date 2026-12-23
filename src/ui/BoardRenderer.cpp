#include "ui/BoardRenderer.h"

#include "raylib.h"

void drawBoard(const GameState& state, const BoardLayout& layout) {
    // TODO (Member 5): draw the 9x9 grid, then the walls, then both pawns.
}

void drawLegalMoves(const std::vector<Position>& squares,
                    const BoardLayout& layout) {
    // TODO (Member 5): highlight each square.
}

void drawWallPreview(const Wall& wall, bool isLegal,
                     const BoardLayout& layout) {
    // TODO (Member 5): draw a see-through wall, green if it is legal and red if
    // it is not.
}
