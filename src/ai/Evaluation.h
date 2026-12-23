#pragma once

#include "game/GameState.h"

/**
 * @brief How much each feature counts in the evaluation.
 *
 * Kept separate from evaluate() so that different weights can be compared in
 * the experiments.
 */
struct EvaluationWeights {
    // TODO (Member 3): choose the features and weights, and explain each one in
    // the report.
    double pathDifference = 1.0;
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
