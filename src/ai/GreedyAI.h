#pragma once

#include "ai/AIPlayer.h"

/** @brief Always moves the pawn along its shortest path to the goal. */
class GreedyAI : public AIPlayer {
public:
    Move chooseMove(const GameState& state) override;
};
