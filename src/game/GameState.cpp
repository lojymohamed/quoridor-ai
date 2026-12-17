#include "game/GameState.h"

GameState GameState::initial() {
    // TODO (Member 1): set each player's id, starting square, goal row and
    // walls, and make Player One the current player.
    return GameState{};  // placeholder
}

const Player& GameState::player(PlayerId id) const {
    // TODO (Member 1): return the player that matches the id.
    return players[0];  // placeholder
}
