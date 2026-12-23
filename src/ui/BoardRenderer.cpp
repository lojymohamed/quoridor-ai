#include "ui/BoardRenderer.h"

#include "raylib.h"
#include "ui/Renderer.h"

namespace {

constexpr float kBoardMargin = 10.0f;
constexpr float kBoardRoundness = 0.02f;
constexpr float kSquareRoundness = 0.15f;
constexpr int kCornerSegments = 8;
constexpr float kPawnRadiusRatio = 0.35f;  // Relative to the square size.

Rectangle squareBounds(const Position& square, const BoardLayout& layout) {
    const float step = layout.squareSize + layout.gapSize;
    return {layout.left + square.col * step, layout.top + square.row * step,
            layout.squareSize, layout.squareSize};
}

Rectangle wallBounds(const Wall& wall, const BoardLayout& layout) {
    const Rectangle square = squareBounds({wall.row, wall.col}, layout);
    const float length = 2 * layout.squareSize + layout.gapSize;
    if (wall.orientation == WallOrientation::Horizontal) {
        return {square.x, square.y + square.height, length, layout.gapSize};
    }
    return {square.x + square.width, square.y, layout.gapSize, length};
}

void drawBackground(const BoardLayout& layout) {
    const float boardSize =
        kBoardSize * layout.squareSize + (kBoardSize - 1) * layout.gapSize;
    const Rectangle background{layout.left - kBoardMargin,
                               layout.top - kBoardMargin,
                               boardSize + 2 * kBoardMargin,
                               boardSize + 2 * kBoardMargin};
    DrawRectangleRounded(background, kBoardRoundness, kCornerSegments,
                         kGapColor);
}

void drawPawn(const Position& position, Color color,
              const BoardLayout& layout) {
    const Rectangle square = squareBounds(position, layout);
    const Vector2 center{square.x + square.width / 2,
                         square.y + square.height / 2};
    DrawCircleV(center, layout.squareSize * kPawnRadiusRatio, color);
}

}  // namespace

void drawBoard(const GameState& state, const BoardLayout& layout) {
    drawBackground(layout);

    for (int row = 0; row < kBoardSize; ++row) {
        for (int col = 0; col < kBoardSize; ++col) {
            DrawRectangleRounded(squareBounds({row, col}, layout),
                                 kSquareRoundness, kCornerSegments,
                                 kSquareColor);
        }
    }

    for (const Wall& wall : state.board.walls()) {
        DrawRectangleRec(wallBounds(wall, layout), kWallColor);
    }

    drawPawn(state.player(PlayerId::One).position, kPlayerOneColor, layout);
    drawPawn(state.player(PlayerId::Two).position, kPlayerTwoColor, layout);
}

void drawLegalMoves(const std::vector<Position>& squares,
                    const BoardLayout& layout) {
    // TODO (Member 5): highlight each square.
}

void drawWallPreview(const Wall& wall, bool isLegal,
                     const BoardLayout& layout) {
    // TODO (Member 5): draw a see-through wall, green if it is legal and red if
    // it is not.
}
