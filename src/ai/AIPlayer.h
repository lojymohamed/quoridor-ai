#pragma once

#include <cstdint>
#include <memory>

#include "game/GameState.h"
#include "game/Move.h"

/** @brief Computer opponent levels offered in the menu. */
enum class Difficulty { Easy, Medium, Hard };

/** @brief Measurements from one search, used by the experiments. */
struct SearchStats {
    std::int64_t nodesSearched = 0;
    int depthReached = 0;
};

/**
 * @brief Common interface for every computer opponent.
 *
 * The user interface and the experiments only use this class, so they work with
 * any AI level.
 */
class AIPlayer {
public:
    virtual ~AIPlayer() = default;

    /**
     * @brief Chooses a move for the current player.
     *
     * The user interface calls this on a background thread, so implementations
     * must not call raylib or modify shared data.
     *
     * @param state Current game state. The game must not be over.
     * @return A legal move.
     */
    virtual Move chooseMove(const GameState& state) = 0;
};

/**
 * @brief Creates the computer opponent for a difficulty level.
 *
 * @param difficulty Level chosen by the user.
 * @return A new AI player, never null.
 */
std::unique_ptr<AIPlayer> createAIPlayer(Difficulty difficulty);
