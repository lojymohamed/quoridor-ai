#include "ai/RandomAI.h"

#include <cstddef>
#include <random>
#include <vector>

#include "game/GameRules.h"

Move RandomAI::chooseMove(const GameState& state) {
    const std::vector<Move> legalMoves = getLegalMoves(state);
    // The interface requires a legal move; an empty list only occurs if the
    // game is already over, which the caller should prevent.
    if (legalMoves.empty()) {
        return Move{};
    }

    // Seeded once so repeated moves do not restart the same sequence.
    static std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<std::size_t> distribution(
        0, legalMoves.size() - 1);
    return legalMoves[distribution(generator)];
}
