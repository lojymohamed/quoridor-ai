#include "game/Board.h"

#include <algorithm>

bool Board::isInside(const Position& position) const {
    return position.row >= 0 && position.row < kBoardSize &&
           position.col >= 0 && position.col < kBoardSize;
}

bool Board::isBlocked(const Position& from, const Position& to) const {
    // Each edge is stored on its upper or left square.
    const int row = std::min(from.row, to.row);
    const int col = std::min(from.col, to.col);
    return from.col == to.col ? blockedBelow_[row][col]
                              : blockedRight_[row][col];
}

void Board::addWall(const Wall& wall) {
    walls_.push_back(wall);
    if (wall.orientation == WallOrientation::Horizontal) {
        blockedBelow_[wall.row][wall.col] = true;
        blockedBelow_[wall.row][wall.col + 1] = true;
    } else {
        blockedRight_[wall.row][wall.col] = true;
        blockedRight_[wall.row + 1][wall.col] = true;
    }
}

const std::vector<Wall>& Board::walls() const {
    return walls_;
}
