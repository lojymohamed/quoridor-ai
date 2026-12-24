#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "ai/AlphaBeta.h"
#include "ai/GreedyAI.h"
#include "ai/Minimax.h"
#include "ai/RandomAI.h"
#include "experiments/Benchmark.h"
#include "experiments/Statistics.h"
#include "experiments/Tournament.h"
#include "game/GameRules.h"

namespace {

constexpr int kExperimentCount = 6;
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

void printMatchup(const std::string& label, AIPlayer& first, AIPlayer& second) {
    const TournamentResult result =
        runTournament(first, second, kGamesPerMatchup);
    std::cout << label << ": " << result.firstWins << " - "
              << result.secondWins << " (" << result.unfinished
              << " unfinished), first player won "
              << winRatePercent(result.firstWins, result.gamesPlayed) << "%"
              << std::endl;
}

void printBenchmarks() {
    const std::vector<GameState> positions =
        makePositions(kBenchmarkPositionCount);

    const PruningResult pruning = comparePruning(positions, kMediumDepth);
    std::cout << "Pruning (" << positions.size() << " positions, depth "
              << kMediumDepth << "):\n"
              << "  average Minimax nodes: " << pruning.averageMinimaxNodes
              << "\n  average AlphaBeta nodes: "
              << pruning.averageAlphaBetaNodes << std::endl;

    const double depth = averageDepthReached(positions, kHardTimeLimit);
    std::cout << "Average depth reached (" << kHardTimeLimit.count()
              << " ms per move): " << depth << std::endl;
}

void runExperiment(int number) {
    const auto easy = createAIPlayer(Difficulty::Easy);
    const auto medium = createAIPlayer(Difficulty::Medium);
    const auto hard = createAIPlayer(Difficulty::Hard);
    RandomAI random;
    GreedyAI greedy;

    switch (number) {
        case 1:
            printMatchup("Easy vs Medium", *easy, *medium);
            break;
        case 2:
            printMatchup("Easy vs Hard", *easy, *hard);
            break;
        case 3:
            printMatchup("Medium vs Hard", *medium, *hard);
            break;
        case 4:
            printMatchup("Hard vs RandomAI", *hard, random);
            break;
        case 5:
            printMatchup("Hard vs GreedyAI", *hard, greedy);
            break;
        case 6:
            printBenchmarks();
            break;
    }
}

}  // namespace

// Runs one experiment if its number is given, such as "experiments 3", so that
// several can run at the same time. Otherwise runs all of them in order.
int main(int argc, char* argv[]) {
    if (argc < 2) {
        for (int number = 1; number <= kExperimentCount; ++number) {
            runExperiment(number);
        }
        return 0;
    }

    const int number = std::atoi(argv[1]);
    if (number < 1 || number > kExperimentCount) {
        std::cerr << "Choose an experiment from 1 to " << kExperimentCount
                  << ".\n";
        return 1;
    }
    runExperiment(number);
    return 0;
}
