#pragma once

#include "ai/AIPlayer.h"

/** @brief Outcome of a series of games between two AI players. */
struct TournamentResult {
    int gamesPlayed = 0;
    int firstWins = 0;
    int secondWins = 0;
    int unfinished = 0;  ///< Games stopped because they ran too long.
};

/**
 * @brief Plays a series of games between two AI players.
 *
 * The players swap sides after every game, so neither benefits from always
 * moving first.
 *
 * @param first  First AI player.
 * @param second Second AI player.
 * @param games  Number of games to play.
 * @return Number of wins for each AI player.
 */
TournamentResult runTournament(AIPlayer& first, AIPlayer& second, int games);
