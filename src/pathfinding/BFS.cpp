#include "pathfinding/BFS.h"

#include <algorithm>
#include <array>
#include <cstddef>

namespace {

constexpr int kSquareCount = kBoardSize * kBoardSize;
constexpr int kUnvisited = -1;

// Up, down, left and right, as row and column offsets.
constexpr std::array<Position, 4> kDirections{{
    {-1, 0},
    {1, 0},
    {0, -1},
    {0, 1},
}};

int indexOf(const Position& position) {
    return position.row * kBoardSize + position.col;
}

Position positionOf(int index) {
    return {index / kBoardSize, index % kBoardSize};
}

// Fills `parent` while searching outwards from `start`. Returns the index of
// the first goal-row square reached, or kUnvisited if there is none.
int search(const Board& board, const Position& start, int goalRow,
           std::array<int, kSquareCount>& parent) {
    if (!board.isInside(start)) {
        return kUnvisited;
    }
    parent.fill(kUnvisited);

    // A fixed array avoids heap allocations, because the AI runs this search
    // very often. Each square enters the queue at most once, so it cannot
    // overflow.
    std::array<int, kSquareCount> queue;
    std::size_t head = 0;
    std::size_t tail = 0;

    const int startIndex = indexOf(start);
    parent[startIndex] = startIndex;
    queue[tail++] = startIndex;

    while (head < tail) {
        const int currentIndex = queue[head++];
        const Position current = positionOf(currentIndex);
        if (current.row == goalRow) {
            return currentIndex;
        }

        for (const Position& step : kDirections) {
            const Position next{current.row + step.row,
                                current.col + step.col};
            // Ignore squares off the board or behind a wall.
            if (!board.isInside(next) || board.isBlocked(current, next)) {
                continue;
            }
            const int nextIndex = indexOf(next);
            if (parent[nextIndex] == kUnvisited) {
                parent[nextIndex] = currentIndex;
                queue[tail++] = nextIndex;
            }
        }
    }
    return kUnvisited;
}

}  // namespace

std::vector<Position> breadthFirstSearch(const Board& board,
                                         const Position& start, int goalRow) {
    std::array<int, kSquareCount> parent;
    const int end = search(board, start, goalRow, parent);
    if (end == kUnvisited) {
        return {};
    }

    // Parent links lead from the goal back to the start, so the path is
    // collected in reverse and then flipped.
    std::vector<Position> path;
    for (int i = end; i != indexOf(start); i = parent[i]) {
        path.push_back(positionOf(i));
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}

int breadthFirstDistance(const Board& board, const Position& start,
                         int goalRow) {
    std::array<int, kSquareCount> parent;
    const int end = search(board, start, goalRow, parent);
    if (end == kUnvisited) {
        return kNoPath;
    }

    int steps = 0;
    for (int i = end; i != indexOf(start); i = parent[i]) {
        ++steps;
    }
    return steps;
}
