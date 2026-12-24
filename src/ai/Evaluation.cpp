#include "ai/Evaluation.h"

#include <cstddef>
#include <optional>

#include "game/GameRules.h"
#include "pathfinding/PathFinder.h"

namespace {

constexpr double kWinScore = 1000000.0;
constexpr double kNoPathDistance = 100.0;

double distanceOrPenalty(const Board& board, const Player& player) {
    const int distance = distanceToGoal(board, player);
    // kNoPath is -1, so substitute a distance longer than any real path.
    return (distance == kNoPath)
        ? kNoPathDistance : static_cast<double>(distance);
}

}  // namespace

double evaluate(const GameState& state, PlayerId player,
                const EvaluationWeights& weights) {
    const std::optional<PlayerId> winner = getWinner(state);
    if (winner) {
        return (*winner == player) ? kWinScore : -kWinScore;
    }

    const PlayerId opponent = opponentOf(player);
    const Player& own = state.players[static_cast<std::size_t>(player)];
    const Player& rival = state.players[static_cast<std::size_t>(opponent)];

    const double pathDifference =
        distanceOrPenalty(state.board, rival)
        - distanceOrPenalty(state.board, own);
    const double wallDifference =
        static_cast<double>(own.wallsLeft - rival.wallsLeft);

    return weights.pathDifference * pathDifference
        + weights.wallDifference * wallDifference;
}
