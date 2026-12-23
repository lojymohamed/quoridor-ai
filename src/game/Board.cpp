#include "game/Board.h"

bool Board::isInside(const Position& position) const {
    // TODO (Member 1): check the row and column against kBoardSize.
    return true;  // placeholder
}

bool Board::isBlocked(const Position& from, const Position& to) const {
    // TODO (Member 1): return true if any wall lies between the two squares.
    return false;  // placeholder
}

void Board::addWall(const Wall& wall) {
    // TODO (Member 1): store the wall.
}

const std::vector<Wall>& Board::walls() const {
    return walls_;
}
