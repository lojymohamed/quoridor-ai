#pragma once

#include "raylib.h"

inline constexpr int kWindowWidth = 1000;
inline constexpr int kWindowHeight = 760;
inline constexpr int kTargetFps = 60;
inline constexpr const char* kWindowTitle = "Quoridor";

// TODO (Member 5): add the colors shared by all screens.

/**
 * @brief Draws a button.
 *
 * @param bounds    Position and size of the button.
 * @param label     Text shown on the button.
 * @param isHovered Whether the mouse is over the button.
 */
void drawButton(const Rectangle& bounds, const char* label, bool isHovered);
