#include "ai/AlphaBeta.h"

#include <limits>

#include "ai/Evaluation.h"

AlphaBeta::AlphaBeta(std::chrono::milliseconds timeLimit)
    : timeLimit_(timeLimit), maxDepth_(std::numeric_limits<int>::max()) {}

AlphaBeta::AlphaBeta(int maxDepth)
    : timeLimit_(std::chrono::milliseconds::max()), maxDepth_(maxDepth) {}

Move AlphaBeta::chooseMove(const GameState& state) {
    // TODO (Member 4): search one depth at a time with alpha-beta pruning,
    // until maxDepth_ or timeLimit_ is reached:
    //   - return the best move from the last depth that finished
    //   - always return a legal move before the time runs out
    //   - order the moves so that strong ones are searched first
    //   - record the nodes and the depth reached in stats_
    stats_ = SearchStats{};
    return Move{};  // placeholder, not a legal move
}

const SearchStats& AlphaBeta::lastSearchStats() const {
    return stats_;
}
