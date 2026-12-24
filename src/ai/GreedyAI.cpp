#include "ai/GreedyAI.h"

#include <cstddef>
#include <limits>
#include <vector>

#include "game/GameRules.h"
#include "pathfinding/PathFinder.h"

Move GreedyAI::chooseMove(const GameState& state) {
    const std::vector<Position> destinations = getLegalPawnMoves(state);
    if (destinations.empty()) {
        return Move{};
    }

    // Only the pawn position changes, so no full GameState copy is needed.
    const std::size_t playerIndex =
        static_cast<std::size_t>(state.currentPlayer);
    Player moved = state.players[playerIndex];

    int bestDistance = std::numeric_limits<int>::max();
    Position bestPosition = destinations.front();

    for (const Position& destination : destinations) {
        moved.position = destination;
        const int distance = distanceToGoal(state.board, moved);
        // kNoPath is -1, so map it above every real distance.
        const int score = (distance == kNoPath)
            ? std::numeric_limits<int>::max() : distance;
        if (score < bestDistance) {
            bestDistance = score;
            bestPosition = destination;
        }
    }

    return Move::movePawn(bestPosition);
}
