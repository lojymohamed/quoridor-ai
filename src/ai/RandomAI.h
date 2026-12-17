#pragma once

#include "ai/AIPlayer.h"

/** @brief Plays a random legal move. */
class RandomAI : public AIPlayer {
public:
    Move chooseMove(const GameState& state) override;
};
