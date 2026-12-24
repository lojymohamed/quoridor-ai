#include <chrono>
#include <cstddef>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "ai/AlphaBeta.h"
#include "ai/GreedyAI.h"
#include "ai/Minimax.h"
#include "ai/RandomAI.h"
#include "experiments/Benchmark.h"
#include "experiments/Tournament.h"
#include "game/GameRules.h"

namespace {

constexpr int kGamesPerMatchup = 50;
constexpr int kBenchmarkPositionCount = 20;
constexpr unsigned int kPositionSeed = 42;

// Builds reproducible legal mid-game positions with mixed greedy and
// pseudo-random moves.
std::vector<GameState> makePositions(int count) {
    std::vector<GameState> positions;
    std::mt19937 generator(kPositionSeed);
    GreedyAI greedy;
    GameState state = GameState::initial();
    int movesPlayed = 0;

    while (static_cast<int>(positions.size()) < count) {
        if (getWinner(state) || getLegalMoves(state).empty()) {
            state = GameState::initial();
        }
        if (movesPlayed % 3 == 0) {
            applyMove(state, greedy.chooseMove(state));
        } else {
            const std::vector<Move> legal = getLegalMoves(state);
            std::uniform_int_distribution<std::size_t> distribution(
                0, legal.size() - 1);
            applyMove(state, legal[distribution(generator)]);
        }
        ++movesPlayed;
        // Save only valid, unfinished positions.
        if (movesPlayed % 2 == 0 && !getWinner(state)
            && !getLegalMoves(state).empty()) {
            positions.push_back(state);
        }
    }
    return positions;
}

void printMatchup(const std::string& label, AIPlayer& first, AIPlayer& second,
                  int games) {
    const TournamentResult result = runTournament(first, second, games);
    std::cout << label << ": " << result.firstWins << " - "
              << result.secondWins << " (" << result.unfinished
              << " unfinished)\n";
}

}  // namespace

int main() {
    auto easy = createAIPlayer(Difficulty::Easy);
    auto medium = createAIPlayer(Difficulty::Medium);
    auto hard = createAIPlayer(Difficulty::Hard);
    RandomAI random;
    GreedyAI greedy;

    std::cout << "Tournaments (" << kGamesPerMatchup
              << " games each, Hard limited to " << kHardTimeLimit.count()
              << " ms per move, seeded random openings):\n";
    printMatchup("Easy vs Medium", *easy, *medium, kGamesPerMatchup);
    printMatchup("Easy vs Hard", *easy, *hard, kGamesPerMatchup);
    printMatchup("Medium vs Hard", *medium, *hard, kGamesPerMatchup);
    printMatchup("Hard vs RandomAI", *hard, random, kGamesPerMatchup);
    printMatchup("Hard vs GreedyAI", *hard, greedy, kGamesPerMatchup);

    const std::vector<GameState> positions =
        makePositions(kBenchmarkPositionCount);
    const PruningResult pruning = comparePruning(positions, kMediumDepth);
    std::cout << "\nPruning (" << positions.size() << " positions, depth "
              << kMediumDepth << "):\n"
              << "  average Minimax nodes: " << pruning.averageMinimaxNodes
              << "\n  average AlphaBeta nodes: "
              << pruning.averageAlphaBetaNodes << "\n";

    const double depth = averageDepthReached(positions, kHardTimeLimit);
    std::cout << "\nAverage depth reached (" << kHardTimeLimit.count()
              << " ms per move): " << depth << "\n";
    return 0;
}
