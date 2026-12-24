#pragma once

#include <vector>

#include "game/GameState.h"
#include "raylib.h"

/**
 * @brief Where the board is drawn in the window, in pixels.
 *
 * Shared by BoardRenderer and InputHandler so that clicks always match what is
 * drawn.
 */
struct BoardLayout {
    float left = 40.0f;
    float top = 40.0f;
    float squareSize = 64.0f;
    float gapSize = 12.0f;  ///< Space between squares, where walls are placed.
};

/** @brief Returns the width and height of the whole board, in pixels. */
float boardSize(const BoardLayout& layout);

/**
 * @brief Draws the squares, walls and pawns.
 *
 * @param state  Game state to draw.
 * @param layout Position and size of the board.
 */
void drawBoard(const GameState& state, const BoardLayout& layout);

/**
 * @brief Highlights the squares the current player can move to.
 *
 * @param squares Legal destination squares.
 * @param color   Color of the current player.
 * @param layout  Position and size of the board.
 */
void drawLegalMoves(const std::vector<Position>& squares, const Color& color,
                    const BoardLayout& layout);

/**
 * @brief Previews the wall under the mouse before it is placed.
 *
 * @param wall    Wall to preview.
 * @param isLegal Whether the wall can be placed, which decides its color.
 * @param layout  Position and size of the board.
 */
void drawWallPreview(const Wall& wall, bool isLegal, const BoardLayout& layout);
