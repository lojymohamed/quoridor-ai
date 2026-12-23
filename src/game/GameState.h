#pragma once

#include <array>

#include "game/Board.h"
#include "game/Player.h"

/**
 * @brief Everything needed to describe a game at one moment.
 *
 * This is plain data that can be copied freely, so the AI can explore future
 * moves on a copy without affecting the real game. The rules are in
 * GameRules.h.
 */
struct GameState {
    Board board;
    std::array<Player, 2> players;  ///< Player One, then Player Two.
    PlayerId currentPlayer = PlayerId::One;

    /**
     * @brief Creates the starting position.
     *
     * Player One starts at the center of the bottom row and aims for the top
     * row. Player Two starts at the center of the top row and aims for the
     * bottom row.
     */
    static GameState initial();

    /** @brief Returns the given player's pawn, goal and remaining walls. */
    const Player& player(PlayerId id) const;
};
