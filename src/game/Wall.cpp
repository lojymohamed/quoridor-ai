#include "game/Wall.h"

#include <cstdlib>

bool wallsConflict(const Wall& a, const Wall& b) {
    if (a.orientation != b.orientation) {
        return a.row == b.row && a.col == b.col;
    }
    // Walls are two squares long, so centers one apart still share a square.
    if (a.orientation == WallOrientation::Horizontal) {
        return a.row == b.row && std::abs(a.col - b.col) <= 1;
    }
    return a.col == b.col && std::abs(a.row - b.row) <= 1;
}
