#include "ai/Minimax.h"

#include <limits>
#include <vector>

#include "ai/Evaluation.h"
#include "game/GameRules.h"

namespace {

double search(const GameState& state, int depth,
              const EvaluationWeights& weights, SearchStats& stats) {
    ++stats.nodesSearched;
    if (depth <= 0 || getWinner(state)) {
        return evaluate(state, state.currentPlayer, weights);
    }

    const std::vector<Move> legalMoves = getLegalMoves(state);
    if (legalMoves.empty()) {
        // No legal moves and no winner: score the position as it stands.
        return evaluate(state, state.currentPlayer, weights);
    }

    double best = -std::numeric_limits<double>::infinity();
    for (const Move& move : legalMoves) {
        GameState next = state;
        applyMove(next, move);
        const double score = -search(next, depth - 1, weights, stats);
        if (score > best) {
            best = score;
        }
    }
    return best;
}

}  // namespace

Minimax::Minimax(int depth, const EvaluationWeights& weights)
    : depth_(depth), weights_(weights) {}

Move Minimax::chooseMove(const GameState& state) {
    stats_ = SearchStats{0, depth_};
    const std::vector<Move> legalMoves = getLegalMoves(state);
    if (legalMoves.empty()) {
        return Move{};
    }

    ++stats_.nodesSearched;
    double bestScore = -std::numeric_limits<double>::infinity();
    Move bestMove = legalMoves.front();

    for (const Move& move : legalMoves) {
        GameState next = state;
        applyMove(next, move);
        const double score = -search(next, depth_ - 1, weights_, stats_);
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}

const SearchStats& Minimax::lastSearchStats() const {
    return stats_;
}
