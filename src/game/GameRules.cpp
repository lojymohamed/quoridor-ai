#include "game/GameRules.h"

#include <algorithm>
#include <array>

#include "pathfinding/PathFinder.h"

namespace
{

    // Wall centers lie between squares, so there is one fewer per side.
    constexpr int kWallCenters = kBoardSize - 1;

    // Checks the board edge and walls between adjacent squares, but not pawns.
    bool canStep(const Board &board, const Position &from, const Position &to)
    {
        return board.isInside(to) && !board.isBlocked(from, to);
    }

    bool isWallInside(const Wall &wall)
    {
        return wall.row >= 0 && wall.row < kWallCenters && wall.col >= 0 &&
               wall.col < kWallCenters;
    }

    // A point where grid lines meet, from 0 to kBoardSize on each axis.
    struct Point
    {
        int row;
        int col;
    };

    // The two ends and the center of a wall.
    std::array<Point, 3> pointsOf(const Wall &wall)
    {
        const int row = wall.row + 1;
        const int col = wall.col + 1;
        if (wall.orientation == WallOrientation::Horizontal)
        {
            return {{{row, col - 1}, {row, col}, {row, col + 1}}};
        }
        return {{{row - 1, col}, {row, col}, {row + 1, col}}};
    }

    bool isOnEdgeOrWall(const Point &point, const std::vector<Wall> &walls)
    {
        if (point.row == 0 || point.row == kBoardSize || point.col == 0 ||
            point.col == kBoardSize)
        {
            return true;
        }
        for (const Wall &wall : walls)
        {
            for (const Point &other : pointsOf(wall))
            {
                if (other.row == point.row && other.col == point.col)
                {
                    return true;
                }
            }
        }
        return false;
    }

    // A wall can only cut off a path if it closes a barrier, which needs at
    // least two of its points to touch the board edge or other walls.
    bool couldCloseOffPath(const Wall &wall, const std::vector<Wall> &walls)
    {
        int touching = 0;
        for (const Point &point : pointsOf(wall))
        {
            if (isOnEdgeOrWall(point, walls))
            {
                ++touching;
            }
        }
        return touching >= 2;
    }

} // namespace

std::vector<Position> getLegalPawnMoves(const GameState &state)
{
    constexpr Position kDirections[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    const Board &board = state.board;
    const Position pawn = state.player(state.currentPlayer).position;
    const Position opponent =
        state.player(opponentOf(state.currentPlayer)).position;

    std::vector<Position> moves;
    for (const Position &dir : kDirections)
    {
        const Position next{pawn.row + dir.row, pawn.col + dir.col};
        if (!canStep(board, pawn, next))
        {
            continue;
        }
        if (!(next == opponent))
        {
            moves.push_back(next);
            continue;
        }

        const Position jump{next.row + dir.row, next.col + dir.col};
        if (canStep(board, next, jump))
        {
            moves.push_back(jump);
            continue;
        }

        // Swapping the row and column steps gives the two sideways directions.
        const Position sides[] = {{next.row + dir.col, next.col + dir.row},
                                  {next.row - dir.col, next.col - dir.row}};
        for (const Position &side : sides)
        {
            if (canStep(board, next, side))
            {
                moves.push_back(side);
            }
        }
    }
    return moves;
}

bool canPlaceWall(const GameState &state, const Wall &wall)
{
    if (state.player(state.currentPlayer).wallsLeft <= 0 ||
        !isWallInside(wall))
    {
        return false;
    }
    for (const Wall &placed : state.board.walls())
    {
        if (wallsConflict(placed, wall))
        {
            return false;
        }
    }

    // Both players have a path now, so a wall that cannot close a barrier
    // leaves it that way. The path check is slowest, so it runs last.
    if (!couldCloseOffPath(wall, state.board.walls()))
    {
        return true;
    }
    GameState next = state;
    next.board.addWall(wall);
    return bothPlayersCanReachGoal(next);
}

std::vector<Move> getLegalMoves(const GameState &state)
{
    std::vector<Move> moves;
    for (const Position &target : getLegalPawnMoves(state))
    {
        moves.push_back(Move::movePawn(target));
    }
    for (int row = 0; row < kWallCenters; ++row)
    {
        for (int col = 0; col < kWallCenters; ++col)
        {
            for (const WallOrientation orientation :
                 {WallOrientation::Horizontal, WallOrientation::Vertical})
            {
                const Wall wall{row, col, orientation};
                if (canPlaceWall(state, wall))
                {
                    moves.push_back(Move::placeWall(wall));
                }
            }
        }
    }
    return moves;
}

bool isLegalMove(const GameState &state, const Move &move)
{
    if (move.type == MoveType::PlaceWall)
    {
        return canPlaceWall(state, move.wall);
    }
    const std::vector<Position> targets = getLegalPawnMoves(state);
    return std::find(targets.begin(), targets.end(), move.target) !=
           targets.end();
}

void applyMove(GameState &state, const Move &move)
{
    Player &player =
        state.players[state.currentPlayer == PlayerId::One ? 0 : 1];
    if (move.type == MoveType::MovePawn)
    {
        player.position = move.target;
    }
    else
    {
        state.board.addWall(move.wall);
        --player.wallsLeft;
    }
    state.currentPlayer = opponentOf(state.currentPlayer);
}

std::optional<PlayerId> getWinner(const GameState &state)
{
    for (const Player &player : state.players)
    {
        if (player.position.row == player.goalRow)
        {
            return player.id;
        }
    }
    return std::nullopt;
}
