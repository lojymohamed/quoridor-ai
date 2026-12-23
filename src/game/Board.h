#pragma once

#include <array>
#include <vector>

#include "game/Wall.h"

/** @brief Number of rows and columns on the board. */
inline constexpr int kBoardSize = 9;

/**
 * @brief A square on the board.
 *
 * Row 0 is the top row and column 0 is the left column.
 */
struct Position {
    int row = 0;
    int col = 0;
};

inline bool operator==(const Position& a, const Position& b) {
    return a.row == b.row && a.col == b.col;
}

/**
 * @brief The 9x9 grid and the walls placed on it.
 *
 * The board does not know about pawns or turns; those belong to GameState.
 */
class Board {
public:
    /** @brief Checks whether a position lies on the board. */
    bool isInside(const Position& position) const;

    /**
     * @brief Checks whether a wall separates two adjacent squares.
     *
     * @param from First square.
     * @param to   Square directly above, below, left or right of `from`.
     * @return true if a wall lies between the squares, false otherwise.
     */
    bool isBlocked(const Position& from, const Position& to) const;

    /**
     * @brief Adds a wall without checking that it is legal.
     *
     * Call canPlaceWall() first when the wall comes from a player.
     *
     * @param wall Wall to add.
     */
    void addWall(const Wall& wall);

    /** @brief Returns all walls on the board, in the order they were placed. */
    const std::vector<Wall>& walls() const;

private:
    using EdgeGrid = std::array<std::array<bool, kBoardSize>, kBoardSize>;

    std::vector<Wall> walls_;

    // The same walls, stored by the squares they touch so that isBlocked()
    // does not search the list. Pathfinding calls it many times per move.
    EdgeGrid blockedBelow_{};
    EdgeGrid blockedRight_{};
};
