#pragma once

#include <optional>

#include "game/Board.h"
#include "game/Wall.h"
#include "raylib.h"
#include "ui/BoardRenderer.h"

/** @brief Checks whether the mouse is over an area of the window. */
bool isHovered(const Rectangle& bounds);

/** @brief Checks whether an area was clicked during this frame. */
bool isClicked(const Rectangle& bounds);

/**
 * @brief Finds the square under the mouse.
 *
 * @param mouse  Mouse position in the window.
 * @param layout Position and size of the board.
 * @return The square, or std::nullopt if the mouse is not over one.
 */
std::optional<Position> squareAt(const Vector2& mouse,
                                 const BoardLayout& layout);

/**
 * @brief Finds the wall slot under the mouse.
 *
 * Only converts the mouse position. The wall may still be illegal, so check it
 * with canPlaceWall().
 *
 * @param mouse  Mouse position in the window.
 * @param layout Position and size of the board.
 * @return The wall, or std::nullopt if the mouse is not between squares.
 */
std::optional<Wall> wallSlotAt(const Vector2& mouse, const BoardLayout& layout);
