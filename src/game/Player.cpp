#include "game/Player.h"

PlayerId opponentOf(PlayerId player) {
    return player == PlayerId::One ? PlayerId::Two : PlayerId::One;
}
