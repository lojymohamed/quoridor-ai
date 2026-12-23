#pragma once

#include <optional>
#include <vector>

#include "game/GameState.h"
#include "game/Move.h"

/**
 * @brief Lists the squares the current player's pawn may move to.
 *
 * Includes jumps over the opponent, and diagonal moves around the opponent
 * when a wall or the board edge blocks the straight jump.
 *
 * @param state Current game state.
 * @return Legal destination squares.
 */
std::vector<Position> getLegalPawnMoves(const GameState& state);

/**
 * @brief Checks whether the current player may legally place a wall.
 *
 * A wall is legal if the player has walls remaining, it lies fully on the
 * board, it does not overlap or cross an existing wall, and both players
 * still have a path to their goal.
 *
 * @param state Current game state.
 * @param wall  Wall to validate.
 * @return true if the wall can be placed, false otherwise.
 */
bool canPlaceWall(const GameState& state, const Wall& wall);

/**
 * @brief Lists every legal move for the current player.
 *
 * @param state Current game state.
 * @return All legal pawn moves and wall placements.
 */
std::vector<Move> getLegalMoves(const GameState& state);

/**
 * @brief Checks whether a move is legal for the current player.
 *
 * @param state Current game state.
 * @param move  Move to validate.
 * @return true if the move is legal, false otherwise.
 */
bool isLegalMove(const GameState& state, const Move& move);

/**
 * @brief Plays a move and passes the turn to the other player.
 *
 * The move is not validated here, because the AI applies many moves it already
 * knows are legal. Check moves from a person with isLegalMove() first.
 *
 * @param state Game state to update.
 * @param move  Legal move to play.
 */
void applyMove(GameState& state, const Move& move);

/**
 * @brief Finds the winner, if the game is over.
 *
 * @param state Current game state.
 * @return The player who reached their goal row, or std::nullopt if the game
 *         is still in progress.
 */
std::optional<PlayerId> getWinner(const GameState& state);
