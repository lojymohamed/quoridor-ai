
#include "experiments/Benchmark.h"

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "ai/AlphaBeta.h"
#include "ai/Minimax.h"
#include "experiments/Statistics.h"

PruningResult comparePruning(
    const std::vector<GameState>& positions,
    int depth) {

    if (depth < 1) {
        throw std::invalid_argument("Depth must be at least 1");
    }

    Minimax minimax(depth);
    AlphaBeta alphaBeta(depth);

    std::vector<double> minimaxNodes;
    std::vector<double> alphaBetaNodes;

    minimaxNodes.reserve(positions.size());
    alphaBetaNodes.reserve(positions.size());

    for (const GameState& position : positions) {

        minimax.chooseMove(position);

        minimaxNodes.push_back(
            static_cast<double>(
                minimax.lastSearchStats().nodesSearched
            )
        );

        alphaBeta.chooseMove(position);

        alphaBetaNodes.push_back(
            static_cast<double>(
                alphaBeta.lastSearchStats().nodesSearched
            )
        );
    }

    return {
        mean(minimaxNodes),
        mean(alphaBetaNodes)
    };
}


double averageDepthReached(
    const std::vector<GameState>& positions,
    std::chrono::milliseconds timeLimit) {

    if (timeLimit.count() < 0) {
        throw std::invalid_argument(
            "Time limit cannot be negative"
        );
    }

    if (positions.empty()) {
        return 0.0;
    }

    AlphaBeta alphaBeta(timeLimit);

    std::vector<double> depths;
    depths.reserve(positions.size());

    for (std::size_t i = 0; i < positions.size(); ++i) {

        const auto start = std::chrono::steady_clock::now();

        alphaBeta.chooseMove(positions[i]);

        const auto end = std::chrono::steady_clock::now();

        const auto elapsed =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                end - start
            ).count();

        const SearchStats& stats =
            alphaBeta.lastSearchStats();

        std::cout
            << "Position " << i + 1
            << " | Depth: " << stats.depthReached
            << " | Nodes: " << stats.nodesSearched
            << " | Time: " << elapsed << " ms\n";

        depths.push_back(
            static_cast<double>(stats.depthReached)
        );
    }

    return mean(depths);
}
