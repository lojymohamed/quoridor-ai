#include "pathfinding/PathFinder.h"

#include "pathfinding/BFS.h"

std::vector<Position> findPathToGoal(const Board& board, const Player& player) {
    return breadthFirstSearch(board, player.position, player.goalRow);
}

int distanceToGoal(const Board& board, const Player& player) {
    const std::vector<Position> path = findPathToGoal(board, player);
    if (path.empty()) {
        return kNoPath;
    }
    // The path includes the starting square, which is not a step.
    return static_cast<int>(path.size()) - 1;
}

bool bothPlayersCanReachGoal(const GameState& state) {
    for (const Player& player : state.players) {
        if (findPathToGoal(state.board, player).empty()) {
            return false;
        }
    }
    return true;
}
