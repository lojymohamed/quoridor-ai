
#pragma once

#include <chrono>
#include <vector>

#include "game/GameState.h"

struct PruningResult {
    double averageMinimaxNodes = 0.0;
    double averageAlphaBetaNodes = 0.0;
};

PruningResult comparePruning(
    const std::vector<GameState>& positions,
    int depth
);

double averageDepthReached(
    const std::vector<GameState>& positions,
    std::chrono::milliseconds timeLimit
);
