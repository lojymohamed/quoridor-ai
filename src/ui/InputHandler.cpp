#include "ui/InputHandler.h"

#include <algorithm>
#include <cmath>

namespace {

// Gaps are narrow, so the mouse may be this many pixels outside one and still
// select a wall instead of a square.
constexpr float kWallHoverMargin = 6.0f;

bool isOverBoard(const Vector2& mouse, const BoardLayout& layout) {
    const float size = boardSize(layout);
    return CheckCollisionPointRec(mouse, {layout.left, layout.top, size, size});
}

// The helpers below work on one axis at a time. `offset` is the distance from
// the top or left edge of the board.

int squareIndexAt(float offset, const BoardLayout& layout) {
    const float step = layout.squareSize + layout.gapSize;
    return std::min(static_cast<int>(offset / step), kBoardSize - 1);
}

// Gap 0 lies between squares 0 and 1.
std::optional<int> gapIndexAt(float offset, const BoardLayout& layout) {
    const float step = layout.squareSize + layout.gapSize;
    for (int i = 0; i < kBoardSize - 1; ++i) {
        const float gapStart = i * step + layout.squareSize;
        const float gapEnd = gapStart + layout.gapSize;
        if (offset >= gapStart - kWallHoverMargin &&
            offset <= gapEnd + kWallHoverMargin) {
            return i;
        }
    }
    return std::nullopt;
}

int nearestCornerIndex(float offset, const BoardLayout& layout) {
    const float step = layout.squareSize + layout.gapSize;
    const float firstCorner = layout.squareSize + layout.gapSize / 2;
    const int index =
        static_cast<int>(std::round((offset - firstCorner) / step));
    return std::clamp(index, 0, kBoardSize - 2);
}

}  // namespace

bool isHovered(const Rectangle& bounds) {
    return CheckCollisionPointRec(GetMousePosition(), bounds);
}

bool isClicked(const Rectangle& bounds) {
    return isHovered(bounds) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

std::optional<Position> squareAt(const Vector2& mouse,
                                 const BoardLayout& layout) {
    const float x = mouse.x - layout.left;
    const float y = mouse.y - layout.top;
    if (!isOverBoard(mouse, layout) || gapIndexAt(x, layout) ||
        gapIndexAt(y, layout)) {
        return std::nullopt;
    }
    return Position{squareIndexAt(y, layout), squareIndexAt(x, layout)};
}

std::optional<Wall> wallSlotAt(const Vector2& mouse,
                               const BoardLayout& layout) {
    if (!isOverBoard(mouse, layout)) {
        return std::nullopt;
    }

    const float x = mouse.x - layout.left;
    const float y = mouse.y - layout.top;
    const std::optional<int> rowGap = gapIndexAt(y, layout);
    const std::optional<int> colGap = gapIndexAt(x, layout);

    // Where two gaps cross, the direction of the wall is unclear.
    if (rowGap && colGap) {
        return std::nullopt;
    }
    if (rowGap) {
        return Wall{*rowGap, nearestCornerIndex(x, layout),
                    WallOrientation::Horizontal};
    }
    if (colGap) {
        return Wall{nearestCornerIndex(y, layout), *colGap,
                    WallOrientation::Vertical};
    }
    return std::nullopt;
}
