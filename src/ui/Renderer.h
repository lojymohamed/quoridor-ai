#pragma once

#include "raylib.h"

inline constexpr int kWindowWidth = 1000;
inline constexpr int kWindowHeight = 760;
inline constexpr int kTargetFps = 60;
inline constexpr const char* kWindowTitle = "Quoridor";

// Colors shared by all screens, as red, green, blue and opacity.
inline constexpr Color kBackgroundColor{20, 24, 31, 255};
inline constexpr Color kPanelColor{29, 35, 45, 255};
inline constexpr Color kSquareColor{42, 49, 61, 255};
inline constexpr Color kGapColor{27, 32, 41, 255};
inline constexpr Color kWallColor{242, 181, 68, 255};
inline constexpr Color kPlayerOneColor{76, 194, 255, 255};
inline constexpr Color kPlayerTwoColor{255, 107, 138, 255};
inline constexpr Color kLegalWallColor{61, 220, 132, 255};
inline constexpr Color kIllegalWallColor{255, 77, 77, 255};
inline constexpr Color kTextColor{241, 244, 248, 255};
inline constexpr Color kMutedTextColor{163, 174, 189, 255};
inline constexpr Color kDisabledTextColor{92, 102, 118, 255};
inline constexpr Color kPrimaryButtonColor{76, 194, 255, 255};
inline constexpr Color kPrimaryButtonHoverColor{122, 211, 255, 255};
inline constexpr Color kPrimaryButtonTextColor{11, 26, 36, 255};
inline constexpr Color kSecondaryButtonColor{50, 59, 73, 255};
inline constexpr Color kSecondaryButtonHoverColor{65, 76, 93, 255};
inline constexpr Color kDangerButtonColor{255, 77, 77, 255};
inline constexpr Color kDangerButtonHoverColor{255, 112, 112, 255};
inline constexpr Color kDangerButtonTextColor{42, 8, 8, 255};

/** @brief How much a button stands out from the others. */
enum class ButtonStyle { Primary, Secondary, Danger, Dark, Disabled };

/**
 * @brief Draws a button.
 *
 * @param bounds    Position and size of the button.
 * @param label     Text shown on the button.
 * @param style     Primary for the main action, Secondary for the rest,
 *                  Danger for an action that cannot be undone, Dark for a
 *                  button on a light row, and Disabled for a button that
 *                  cannot be used.
 * @param isHovered Whether the mouse is over the button.
 */
void drawButton(const Rectangle& bounds, const char* label, ButtonStyle style,
                bool isHovered);
