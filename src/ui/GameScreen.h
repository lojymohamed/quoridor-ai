#pragma once

#include <future>

#include "game/GameState.h"
#include "game/Move.h"
#include "ui/BoardRenderer.h"
#include "ui/Menu.h"

/**
 * @brief The match: the board, the information panel and the result.
 *
 * Asks the game rules whether each move is legal and never decides that itself.
 */
class GameScreen {
public:
    /**
     * @brief Starts a new game.
     *
     * @param settings Mode and difficulty chosen in the menu.
     */
    explicit GameScreen(const GameSettings& settings);

    /** @brief Handles input and the computer's turn for one frame. */
    void update();

    /** @brief Draws the game. Call between BeginDrawing() and EndDrawing(). */
    void draw() const;

    /** @brief Restarts the game with the same settings. */
    void reset();

    /** @brief Checks whether the user asked to go back to the menu. */
    bool shouldReturnToMenu() const;

private:
    /** @brief Plays the move under the mouse if the board was clicked. */
    void playClickedMove();

    /** @brief Checks whether the computer is the one to move. */
    bool isComputerTurn() const;

    /** @brief Starts the computer's search, or plays its move once ready. */
    void playComputerTurn();

    GameSettings settings_;
    GameState state_;
    BoardLayout layout_;
    bool showInvalidMove_ = false;
    bool shouldReturnToMenu_ = false;
    std::future<Move> computerMove_;  ///< Valid only while it is thinking.
    double thinkingStart_ = 0.0;      ///< In seconds since the program began.
};
