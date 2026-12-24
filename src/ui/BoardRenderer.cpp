#include "ui/BoardRenderer.h"

#include "raylib.h"
#include "ui/Renderer.h"

namespace {

constexpr float kBoardMargin = 10.0f;
constexpr float kBoardRoundness = 0.02f;
constexpr float kSquareRoundness = 0.15f;
constexpr int kCornerSegments = 8;
constexpr float kPawnRadiusRatio = 0.35f;  // Relative to the square size.
constexpr float kGoalRowOpacity = 0.25f;
constexpr float kLegalMoveBorder = 3.0f;
constexpr float kWallPreviewOpacity = 0.7f;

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
    const float size = boardSize(layout) + 2 * kBoardMargin;
    const Rectangle background{layout.left - kBoardMargin,
                               layout.top - kBoardMargin, size, size};
    DrawRectangleRounded(background, kBoardRoundness, kCornerSegments,
                         kGapColor);
}

void drawGoalRow(int row, Color color, const BoardLayout& layout) {
    for (int col = 0; col < kBoardSize; ++col) {
        DrawRectangleRounded(squareBounds({row, col}, layout),
                             kSquareRoundness, kCornerSegments,
                             Fade(color, kGoalRowOpacity));
    }
}

void drawPawn(const Position& position, Color color,
              const BoardLayout& layout) {
    const Rectangle square = squareBounds(position, layout);
    const Vector2 center{square.x + square.width / 2,
                         square.y + square.height / 2};
    DrawCircleV(center, layout.squareSize * kPawnRadiusRatio, color);
}

}  // namespace

float boardSize(const BoardLayout& layout) {
    return kBoardSize * layout.squareSize + (kBoardSize - 1) * layout.gapSize;
}

void drawBoard(const GameState& state, const BoardLayout& layout) {
    drawBackground(layout);

    for (int row = 0; row < kBoardSize; ++row) {
        for (int col = 0; col < kBoardSize; ++col) {
            DrawRectangleRounded(squareBounds({row, col}, layout),
                                 kSquareRoundness, kCornerSegments,
                                 kSquareColor);
        }
    }

    const Player& playerOne = state.player(PlayerId::One);
    const Player& playerTwo = state.player(PlayerId::Two);
    // Each goal row is the opponent's starting side, so it has their color.
    drawGoalRow(playerOne.goalRow, kPlayerTwoColor, layout);
    drawGoalRow(playerTwo.goalRow, kPlayerOneColor, layout);

    for (const Wall& wall : state.board.walls()) {
        DrawRectangleRec(wallBounds(wall, layout), kWallColor);
    }

    drawPawn(playerOne.position, kPlayerOneColor, layout);
    drawPawn(playerTwo.position, kPlayerTwoColor, layout);
}

void drawLegalMoves(const std::vector<Position>& squares, const Color& color,
                    const BoardLayout& layout) {
    for (const Position& square : squares) {
        DrawRectangleRoundedLinesEx(squareBounds(square, layout),
                                    kSquareRoundness, kCornerSegments,
                                    kLegalMoveBorder, color);
    }
}

void drawWallPreview(const Wall& wall, bool isLegal,
                     const BoardLayout& layout) {
    const Color color = isLegal ? kLegalWallColor : kIllegalWallColor;
    DrawRectangleRec(wallBounds(wall, layout),
                     Fade(color, kWallPreviewOpacity));
}
