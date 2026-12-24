#pragma once

#include <chrono>
#include <vector>

#include "game/GameState.h"

/** @brief Average nodes searched per move, with and without pruning. */
struct PruningResult {
    double averageMinimaxNodes = 0.0;
    double averageAlphaBetaNodes = 0.0;
};

/**
 * @brief Measures how many nodes alpha-beta pruning saves.
 *
 * Runs Minimax and AlphaBeta on the same positions at the same depth.
 *
 * @param positions Positions to search. The project requires at least 20.
 * @param depth     Search depth for both algorithms.
 * @return Average number of nodes for each algorithm.
 */
PruningResult comparePruning(const std::vector<GameState>& positions,
                             int depth);

/**
 * @brief Measures how deep iterative deepening gets within a time limit.
 *
 * @param positions Positions to search.
 * @param timeLimit Time allowed for each move.
 * @return Average depth reached.
 */
double averageDepthReached(const std::vector<GameState>& positions,
                           std::chrono::milliseconds timeLimit);
