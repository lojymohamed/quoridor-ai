#pragma once

#include "game/Board.h"
#include "game/Wall.h"

/** @brief The two actions a player can take on a turn. */
enum class MoveType { MovePawn, PlaceWall };

/**
 * @brief One turn: either moving the pawn or placing a wall.
 *
 * Shared by the game rules, the AI and the user interface. Create moves with
 * movePawn() or placeWall() so that the type always matches the data.
 */
struct Move {
    MoveType type = MoveType::MovePawn;
    Position target;  ///< Destination square. Used only when moving the pawn.
    Wall wall;        ///< Wall to place. Used only when placing a wall.

    /** @brief Creates a move that takes the pawn to the given square. */
    static Move movePawn(const Position& target) {
        return {MoveType::MovePawn, target, Wall{}};
    }

    /** @brief Creates a move that places the given wall. */
    static Move placeWall(const Wall& wall) {
        return {MoveType::PlaceWall, Position{}, wall};
    }
};
