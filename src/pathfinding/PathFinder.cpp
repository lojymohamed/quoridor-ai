#include "pathfinding/PathFinder.h"

#include "pathfinding/BFS.h"

std::vector<Position> findPathToGoal(const Board& board, const Player& player) {
    // TODO (Member 2): search from the pawn's square to the player's goal row.
    return {};  // placeholder
}

int distanceToGoal(const Board& board, const Player& player) {
    // TODO (Member 2): count the steps on the shortest path. The path includes
    // the starting square, which is not a step.
    return 0;  // placeholder
}

bool bothPlayersCanReachGoal(const GameState& state) {
    // TODO (Member 2): check that each player has a path.
    return true;  // placeholder
}
