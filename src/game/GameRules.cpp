#include "game/GameRules.h"

std::vector<Position> getLegalPawnMoves(const GameState& state) {
    // TODO (Member 1): collect the squares the pawn can reach:
    //   - one step up, down, left or right, if no wall or pawn is in the way
    //   - a straight jump over an adjacent opponent
    //   - a diagonal move around the opponent, only if the straight jump is
    //     blocked by a wall or the board edge
    return {};  // placeholder
}

bool canPlaceWall(const GameState& state, const Wall& wall) {
    // TODO (Member 1): return false if any of these is true:
    //   - the player has no walls left
    //   - the wall goes outside the board
    //   - it overlaps or crosses another wall
    //   - it blocks either player's last path to the goal
    //     (use bothPlayersCanReachGoal() from Member 2)
    return true;  // placeholder
}

std::vector<Move> getLegalMoves(const GameState& state) {
    // TODO (Member 1): combine the legal pawn moves and wall placements.
    return {};  // placeholder
}

bool isLegalMove(const GameState& state, const Move& move) {
    // TODO (Member 1): validate the pawn move or wall, depending on its type.
    return true;  // placeholder
}

void applyMove(GameState& state, const Move& move) {
    // TODO (Member 1): move the pawn, or place the wall and use up one of the
    // player's walls. Then switch the current player.
}

std::optional<PlayerId> getWinner(const GameState& state) {
    // TODO (Member 1): check whether either pawn is on its goal row.
    return std::nullopt;  // placeholder
}
