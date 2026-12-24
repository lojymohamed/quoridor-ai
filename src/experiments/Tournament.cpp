#include "experiments/Tournament.h"

#include <optional>

#include "game/GameRules.h"

namespace {

constexpr int kMaxTurnsPerGame = 200;

// Returns the winner, or std::nullopt if the game hit the turn limit.
std::optional<PlayerId> playGame(AIPlayer& firstPlayer, AIPlayer& secondPlayer,
                                 bool firstIsOne) {
    GameState state = GameState::initial();
    AIPlayer& one = firstIsOne ? firstPlayer : secondPlayer;
    AIPlayer& two = firstIsOne ? secondPlayer : firstPlayer;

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
    for (int game = 0; game < games; ++game) {
        const bool firstIsOne = (game % 2 == 0);
        const std::optional<PlayerId> winner =
            playGame(first, second, firstIsOne);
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
