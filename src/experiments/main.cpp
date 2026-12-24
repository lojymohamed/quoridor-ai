#include <chrono>
#include <iostream>
#include <string>
#include <vector>

#include "ai/AlphaBeta.h"
#include "ai/GreedyAI.h"
#include "ai/RandomAI.h"
#include "experiments/Benchmark.h"
#include "experiments/Tournament.h"
#include "game/GameRules.h"

namespace {

constexpr int kGamesPerMatchup = 4;
// The UI's Hard level uses 2 seconds per move; experiments use less so that
// a whole tournament finishes in a reasonable time.
constexpr std::chrono::milliseconds kTournamentHardTimeLimit{100};
constexpr int kBenchmarkDepth = 2;
constexpr int kBenchmarkPositions = 20;

// Builds legal mid-game positions by playing mixed greedy and random moves.
    std::vector<GameState> makePositions(int count) {
        std::vector<GameState> positions;

        GameState state = GameState::initial();

        GreedyAI greedy;
        RandomAI random;

        int movesPlayed = 0;

        while (static_cast<int>(positions.size()) < count) {

            if (getWinner(state) || getLegalMoves(state).empty()) {
                state = GameState::initial();
            }

            if (movesPlayed % 3 == 0) {
                applyMove(state, greedy.chooseMove(state));
            } else {
                applyMove(state, random.chooseMove(state));
            }

            ++movesPlayed;

            // Save only valid, unfinished positions.
            if (movesPlayed % 2 == 0 &&
                !getWinner(state) &&
                !getLegalMoves(state).empty()) {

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
    AlphaBeta hard(kTournamentHardTimeLimit);
    RandomAI random;
    GreedyAI greedy;

    std::cout << "Tournaments (" << kGamesPerMatchup
              << " games each, Hard limited to "
              << kTournamentHardTimeLimit.count() << " ms per move):\n";
    printMatchup("Easy vs Medium", *easy, *medium, kGamesPerMatchup);
    printMatchup("Easy vs Hard", *easy, hard, kGamesPerMatchup);
    printMatchup("Medium vs Hard", *medium, hard, kGamesPerMatchup);
    printMatchup("Hard vs RandomAI", hard, random, kGamesPerMatchup);
    printMatchup("Hard vs GreedyAI", hard, greedy, kGamesPerMatchup);

    const std::vector<GameState> positions =
        makePositions(kBenchmarkPositions);
    const PruningResult pruning = comparePruning(positions, kBenchmarkDepth);
    std::cout << "\nPruning (" << positions.size() << " positions, depth "
              << kBenchmarkDepth << "):\n"
              << "  average Minimax nodes: " << pruning.averageMinimaxNodes
              << "\n  average AlphaBeta nodes: "
              << pruning.averageAlphaBetaNodes << "\n";

    const double depth = averageDepthReached(positions, kHardTimeLimit);
    std::cout << "\nAverage depth reached (" << kHardTimeLimit.count()
              << " ms per move): " << depth << "\n";
    return 0;
}
