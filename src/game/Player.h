#pragma once

#include "game/Board.h"

/** @brief Number of walls each player starts with. */
inline constexpr int kWallsPerPlayer = 10;

/** @brief Identifies one of the two players. Player One moves first. */
enum class PlayerId { One, Two };

/** @brief A player's pawn, goal and remaining walls. */
struct Player {
    PlayerId id = PlayerId::One;
    Position position;
    int goalRow = 0;
    int wallsLeft = kWallsPerPlayer;
};

/** @brief Returns the other player. */
PlayerId opponentOf(PlayerId player);
