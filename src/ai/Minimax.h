#pragma once

#include "ai/AIPlayer.h"
#include "ai/Evaluation.h"

/** @brief Search depth of the Medium level. The project requires at least 3. */
inline constexpr int kMediumDepth = 3;

/**
 * @brief Minimax search to a fixed depth, without pruning.
 *
 * Also serves as the baseline when measuring how much alpha-beta pruning saves.
 */
class Minimax : public AIPlayer {
public:
    /**
     * @brief Creates a minimax player.
     *
     * @param depth Number of turns to look ahead, counting both players.
     * @param weights Feature weights passed to evaluate().
     */
    explicit Minimax(int depth, const EvaluationWeights& weights = {});

    Move chooseMove(const GameState& state) override;

    /** @brief Returns the measurements from the last chooseMove() call. */
    const SearchStats& lastSearchStats() const;

private:
    int depth_;
    EvaluationWeights weights_;
    SearchStats stats_;
};
