#pragma once

#include <chrono>

#include "ai/AIPlayer.h"

/** @brief Maximum time the Hard level may take for one move. */
inline constexpr std::chrono::milliseconds kHardTimeLimit{2000};

/**
 * @brief Minimax with alpha-beta pruning and iterative deepening.
 *
 * Searches depth 1, then 2, and so on, until it reaches a depth or time limit.
 */
class AlphaBeta : public AIPlayer {
public:
    /**
     * @brief Creates a player limited by time, as used by the Hard level.
     *
     * @param timeLimit Maximum time for one move.
     */
    explicit AlphaBeta(std::chrono::milliseconds timeLimit);

    /**
     * @brief Creates a player limited by depth, with no time limit.
     *
     * Used to compare the number of nodes with Minimax at the same depth.
     *
     * @param maxDepth Number of turns to look ahead, counting both players.
     */
    explicit AlphaBeta(int maxDepth);

    Move chooseMove(const GameState& state) override;

    /** @brief Returns the measurements from the last chooseMove() call. */
    const SearchStats& lastSearchStats() const;

private:
    std::chrono::milliseconds timeLimit_;
    int maxDepth_;
    SearchStats stats_;
};
