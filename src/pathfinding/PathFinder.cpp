#include "pathfinding/PathFinder.h"

std::vector<Position> findPathToGoal(const Board& board, const Player& player) {
    return breadthFirstSearch(board, player.position, player.goalRow);
}

int distanceToGoal(const Board& board, const Player& player) {
    return breadthFirstDistance(board, player.position, player.goalRow);
}

bool bothPlayersCanReachGoal(const GameState& state) {
    for (const Player& player : state.players) {
        if (distanceToGoal(state.board, player) == kNoPath) {
            return false;
        }
    }
    return true;
}
