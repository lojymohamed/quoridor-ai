#include "experiments/Benchmark.h"

#include <vector>

#include "ai/AlphaBeta.h"
#include "ai/Minimax.h"
#include "experiments/Statistics.h"

PruningResult comparePruning(const std::vector<GameState>& positions,
                             int depth) {
    Minimax minimax(depth);
    AlphaBeta alphaBeta(depth);
    std::vector<double> minimaxNodes;
    std::vector<double> alphaBetaNodes;
    minimaxNodes.reserve(positions.size());
    alphaBetaNodes.reserve(positions.size());

    for (const GameState& position : positions) {
        minimax.chooseMove(position);
        minimaxNodes.push_back(
            static_cast<double>(minimax.lastSearchStats().nodesSearched));
        alphaBeta.chooseMove(position);
        alphaBetaNodes.push_back(
            static_cast<double>(alphaBeta.lastSearchStats().nodesSearched));
    }
    return {mean(minimaxNodes), mean(alphaBetaNodes)};
}

double averageDepthReached(const std::vector<GameState>& positions,
                           std::chrono::milliseconds timeLimit) {
    AlphaBeta alphaBeta(timeLimit);
    std::vector<double> depths;
    depths.reserve(positions.size());
    for (const GameState& position : positions) {
        alphaBeta.chooseMove(position);
        depths.push_back(
            static_cast<double>(alphaBeta.lastSearchStats().depthReached));
    }
    return mean(depths);
}
