#include "ai/AlphaBeta.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

#include "ai/Evaluation.h"
#include "game/GameRules.h"

namespace {

constexpr std::int64_t kNodesBetweenTimeChecks = 256;
constexpr int kMaximumSearchDepth = 64;

// The clock is only checked now and then, so the search aims to stop a little
// before the limit to never go over it.
constexpr double kUsableTime = 0.95;

struct SearchContext {
    std::chrono::steady_clock::time_point deadline;
    SearchStats* stats;
    bool timeUp = false;
};

std::chrono::steady_clock::time_point makeDeadline(
    std::chrono::milliseconds timeLimit) {

    if (timeLimit == std::chrono::milliseconds::max()) {
        return std::chrono::steady_clock::time_point::max();
    }

    return std::chrono::steady_clock::now() +
        std::chrono::duration_cast<std::chrono::milliseconds>(
            timeLimit * kUsableTime);
}

bool shouldStopForTime(SearchContext& context) {
    if (context.deadline ==
        std::chrono::steady_clock::time_point::max()) {
        return false;
    }

    if (context.stats->nodesSearched %
        kNodesBetweenTimeChecks != 0) {
        return false;
    }

    context.timeUp =
        std::chrono::steady_clock::now() >= context.deadline;

    return context.timeUp;
}

bool sameMove(const Move& a, const Move& b) {
    if (a.type != b.type) {
        return false;
    }

    return (a.type == MoveType::MovePawn)
        ? a.target == b.target
        : a.wall == b.wall;
}

// Scores a child from the mover's point of view.
double moveOrderScore(
    const GameState& state,
    const Move& move,
    const Move& preferred) {

    if (sameMove(move, preferred)) {
        return std::numeric_limits<double>::infinity();
    }

    GameState next = state;
    applyMove(next, move);

    return evaluate(next, state.currentPlayer);
}

std::vector<Move> orderMoves(
    const GameState& state,
    const std::vector<Move>& moves,
    const Move& preferred) {

    std::vector<std::pair<double, Move>> scored;
    scored.reserve(moves.size());

    for (const Move& move : moves) {
        scored.emplace_back(
            moveOrderScore(state, move, preferred),
            move
        );
    }

    std::stable_sort(
        scored.begin(),
        scored.end(),
        [](const auto& a, const auto& b) {
            return a.first > b.first;
        }
    );

    std::vector<Move> ordered;
    ordered.reserve(scored.size());

    for (const auto& entry : scored) {
        ordered.push_back(entry.second);
    }

    return ordered;
}

double search(
    const GameState& state,
    int depth,
    double alpha,
    double beta,
    SearchContext& context) {

    ++context.stats->nodesSearched;

    if (shouldStopForTime(context)) {
        return 0.0;
    }

    if (depth <= 0 || getWinner(state)) {
        return evaluate(state, state.currentPlayer);
    }

    const std::vector<Move> moves = getLegalMoves(state);

    if (moves.empty()) {
        return evaluate(state, state.currentPlayer);
    }

    double best = -std::numeric_limits<double>::infinity();

    for (const Move& move : orderMoves(state, moves, Move{})) {
        if (context.timeUp) {
            return 0.0;
        }

        GameState next = state;
        applyMove(next, move);

        const double score = -search(
            next,
            depth - 1,
            -beta,
            -alpha,
            context
        );

        if (context.timeUp) {
            return 0.0;
        }

        best = std::max(best, score);
        alpha = std::max(alpha, best);

        if (alpha >= beta) {
            break;
        }
    }

    return best;
}

} // namespace

AlphaBeta::AlphaBeta(std::chrono::milliseconds timeLimit)
    : timeLimit_(timeLimit),
      maxDepth_(kMaximumSearchDepth) {}

AlphaBeta::AlphaBeta(int maxDepth)
    : timeLimit_(std::chrono::milliseconds::max()),
      maxDepth_(maxDepth) {}

Move AlphaBeta::chooseMove(const GameState& state) {
    stats_ = SearchStats{};

    const std::vector<Move> legalMoves = getLegalMoves(state);

    if (legalMoves.empty()) {
        return Move{};
    }

    constexpr double kInfinity =
        std::numeric_limits<double>::infinity();

    SearchContext context{
        makeDeadline(timeLimit_),
        &stats_,
        false
    };

    stats_.nodesSearched = 1;

    Move bestMove = legalMoves.front();

    for (int depth = 1; depth <= maxDepth_; ++depth) {

        if (std::chrono::steady_clock::now() >= context.deadline) {
            break;
        }

        const std::vector<Move> ordered =
            orderMoves(state, legalMoves, bestMove);

        double alpha = -kInfinity;
        double bestScore = -kInfinity;

        Move iterationBest = ordered.front();
        bool completed = true;

        for (const Move& move : ordered) {

            if (std::chrono::steady_clock::now() >= context.deadline) {
                completed = false;
                break;
            }

            GameState next = state;
            applyMove(next, move);

            const double score = -search(
                next,
                depth - 1,
                -kInfinity,
                -alpha,
                context
            );

            if (context.timeUp) {
                completed = false;
                break;
            }

            if (score > bestScore) {
                bestScore = score;
                iterationBest = move;
            }

            alpha = std::max(alpha, score);
        }

        if (!completed) {
            break;
        }

        bestMove = iterationBest;
        stats_.depthReached = depth;

        // The winner is certain, so searching deeper cannot change the move.
        if (std::abs(bestScore) >= kWinScore) {
            break;
        }
    }

    return bestMove;
}

const SearchStats& AlphaBeta::lastSearchStats() const {
    return stats_;
}
