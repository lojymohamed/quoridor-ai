#pragma once

#include "game/GameState.h"

/**
 * @brief Score of a won position. A lost position scores the negative.
 *
 * Far larger than any other score, so a certain win or loss is easy to detect.
 */
inline constexpr double kWinScore = 1000000.0;

/**
 * @brief How much each feature counts in the evaluation.
 *
 * Both weights default to 1.0 as a simple baseline. Kept separate from
 * evaluate() so that different weights can be compared in the experiments.
 */
struct EvaluationWeights {
    /** @brief Opponent's path steps minus own steps; positive means closer. */
    double pathDifference = 1.0;
    /** @brief Own walls left minus opponent's; positive means more options. */
    double wallDifference = 1.0;
};

/**
 * @brief Scores a position from one player's point of view.
 *
 * @param state   Position to score.
 * @param player  Player whose point of view is used.
 * @param weights Weight of each feature.
 * @return Positive if the position favors `player`, negative if it favors the
 *         opponent.
 */
double evaluate(const GameState& state, PlayerId player,
                const EvaluationWeights& weights = {});
