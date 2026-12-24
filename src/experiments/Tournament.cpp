#include "experiments/Tournament.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <random>
#include <vector>

#include "game/GameRules.h"

namespace {

constexpr int kMaxTurnsPerGame = 200;
constexpr int kRandomOpeningMoves = 4;
constexpr std::uint32_t kOpeningSeed = 42;

// Returns the winner, or std::nullopt if the game hit the turn limit.
std::optional<PlayerId> playGame(AIPlayer& firstPlayer, AIPlayer& secondPlayer,
                                 bool firstIsOne, std::mt19937& generator) {
    GameState state = GameState::initial();
    AIPlayer& one = firstIsOne ? firstPlayer : secondPlayer;
    AIPlayer& two = firstIsOne ? secondPlayer : firstPlayer;

    // Seeded openings keep deterministic AIs from repeating the same game.
    for (int move = 0; move < kRandomOpeningMoves; ++move) {
        const std::optional<PlayerId> winner = getWinner(state);
        if (winner) {
            return winner;
        }
        const std::vector<Move> legal = getLegalMoves(state);
        if (legal.empty()) {
            return std::nullopt;
        }
        std::uniform_int_distribution<std::size_t> distribution(
            0, legal.size() - 1);
        applyMove(state, legal[distribution(generator)]);
    }

    for (int turn = 0; turn < kMaxTurnsPerGame; ++turn) {
        const std::optional<PlayerId> winner = getWinner(state);
        if (winner) {
            return winner;
        }
        if (getLegalMoves(state).empty()) {
            return std::nullopt;
        }
        const Move move = (state.currentPlayer == PlayerId::One)
            ? one.chooseMove(state) : two.chooseMove(state);
        applyMove(state, move);
    }
    return getWinner(state);
}

}  // namespace

TournamentResult runTournament(AIPlayer& first, AIPlayer& second, int games) {
    TournamentResult result;
    // One generator across all games so each opening differs but is repeatable.
    std::mt19937 generator(kOpeningSeed);
    for (int game = 0; game < games; ++game) {
        const bool firstIsOne = (game % 2 == 0);
        const std::optional<PlayerId> winner =
            playGame(first, second, firstIsOne, generator);
        ++result.gamesPlayed;
        if (!winner) {
            ++result.unfinished;
        } else if ((*winner == PlayerId::One) == firstIsOne) {
            ++result.firstWins;
        } else {
            ++result.secondWins;
        }
    }
    return result;
}
