#pragma once

#include <vector>

#include "game/GameState.h"

/** @brief Returned by distanceToGoal() when the goal cannot be reached. */
inline constexpr int kNoPath = -1;

/**
 * @brief Finds a shortest path from a player's pawn to their goal row.
 *
 * @param board  Board to search.
 * @param player Player whose path is needed.
 * @return Squares from the pawn to the goal row, both included, or an empty
 *         vector if there is no path.
 */
std::vector<Position> findPathToGoal(const Board& board, const Player& player);

/**
 * @brief Counts the steps on a player's shortest path to their goal row.
 *
 * @param board  Board to search.
 * @param player Player whose distance is needed.
 * @return Number of steps, or kNoPath if there is no path.
 */
int distanceToGoal(const Board& board, const Player& player);

/**
 * @brief Checks the path rule: both players must be able to reach their goal.
 *
 * To test a new wall, add it to a copy of the state and check that copy.
 *
 * @param state Game state to check.
 * @return true if both players have a path, false otherwise.
 */
bool bothPlayersCanReachGoal(const GameState& state);
