#include "game/GameState.h"

GameState GameState::initial() {
    constexpr int kLastRow = kBoardSize - 1;
    constexpr int kCenterCol = kBoardSize / 2;

    GameState state;
    state.players[0] = {PlayerId::One, {kLastRow, kCenterCol}, 0,
                        kWallsPerPlayer};
    state.players[1] = {PlayerId::Two, {0, kCenterCol}, kLastRow,
                        kWallsPerPlayer};
    state.currentPlayer = PlayerId::One;
    return state;
}

const Player& GameState::player(PlayerId id) const {
    return id == PlayerId::One ? players[0] : players[1];
}
