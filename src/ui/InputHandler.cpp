#include "ui/InputHandler.h"

bool isHovered(const Rectangle& bounds) {
    return CheckCollisionPointRec(GetMousePosition(), bounds);
}

bool isClicked(const Rectangle& bounds) {
    return isHovered(bounds) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

std::optional<Position> squareAt(const Vector2& mouse,
                                 const BoardLayout& layout) {
    // TODO (Member 5): convert the mouse position to a row and column. Return
    // std::nullopt over a gap or outside the board.
    return std::nullopt;  // placeholder
}

std::optional<Wall> wallSlotAt(const Vector2& mouse,
                               const BoardLayout& layout) {
    // TODO (Member 5): find the gap under the mouse. A gap between rows gives a
    // horizontal wall, and a gap between columns gives a vertical one.
    return std::nullopt;  // placeholder
}
