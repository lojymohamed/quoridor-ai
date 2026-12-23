#pragma once

#include <vector>

#include "game/Board.h"

/**
 * @brief Finds a shortest path from a square to a goal row using
 *        breadth-first search.
 *
 * Walls block movement. Pawns are ignored, because a pawn can move away and
 * never closes a path permanently.
 *
 * @param board   Board to search.
 * @param start   Starting square.
 * @param goalRow Row to reach.
 * @return Squares from `start` to the goal row, both included, or an empty
 *         vector if the goal row cannot be reached.
 */
std::vector<Position> breadthFirstSearch(const Board& board,
                                         const Position& start, int goalRow);
