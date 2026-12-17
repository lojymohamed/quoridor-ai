#pragma once

/** @brief Direction in which a wall lies on the board. */
enum class WallOrientation { Horizontal, Vertical };

/**
 * @brief A wall, two squares long, lying on the edges between squares.
 *
 * A wall is identified by the corner at its center. The corner (row, col) is
 * the one shared by squares (row, col) and (row + 1, col + 1), so both values
 * range from 0 to 7.
 *
 * - Horizontal: separates rows `row` and `row + 1`, across columns `col` and
 *   `col + 1`.
 * - Vertical: separates columns `col` and `col + 1`, across rows `row` and
 *   `row + 1`.
 */
struct Wall {
    int row = 0;
    int col = 0;
    WallOrientation orientation = WallOrientation::Horizontal;
};

inline bool operator==(const Wall& a, const Wall& b) {
    return a.row == b.row && a.col == b.col && a.orientation == b.orientation;
}

/**
 * @brief Checks whether two walls overlap or cross each other.
 *
 * @param a First wall.
 * @param b Second wall.
 * @return true if the walls cannot both be on the board, false otherwise.
 */
bool wallsConflict(const Wall& a, const Wall& b);
