#include "experiments/Benchmark.h"

PruningResult comparePruning(const std::vector<GameState>& positions,
                             int depth) {
    // TODO (Member 4): search every position with both algorithms and average
    // the node counts from lastSearchStats().
    return PruningResult{};  // placeholder
}

double averageDepthReached(const std::vector<GameState>& positions,
                           std::chrono::milliseconds timeLimit) {
    // TODO (Member 4): average the depth from lastSearchStats().
    return 0.0;  // placeholder
}
