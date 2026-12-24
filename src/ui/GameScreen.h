#pragma once

#include <ctime>
#include <future>
#include <optional>

#include "game/GameState.h"
#include "game/Move.h"
#include "ui/BoardRenderer.h"
#include "ui/GameSettings.h"
#include "ui/SaveGame.h"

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

    /**
     * @brief Continues a saved game.
     *
     * @param save Game to continue.
     * @param slot Slot it was loaded from. Saving again uses the same slot.
     */
    GameScreen(const SavedGame& save, int slot);

    /** @brief Handles input and the computer's turn for one frame. */
    void update();

    /** @brief Draws the game. Call between BeginDrawing() and EndDrawing(). */
    void draw() const;

    /** @brief Restarts the game with the same settings. */
    void reset();

    /**
     * @brief Asks to close the program.
     *
     * If the game has unsaved moves, the user is asked about them first.
     */
    void requestQuit();

    /** @brief Checks whether the game should go back to the menu. */
    bool shouldReturnToMenu() const;

    /** @brief Checks whether the program should close. */
    bool shouldQuit() const;

private:
    /** @brief Where to go when the user leaves the game. */
    enum class Destination { Menu, Quit };

    /** @brief The dialog that is open on top of the game. */
    enum class Dialog { None, Leave, ReplaceSave };

    /** @brief Checks whether an unfinished game has moves to save. */
    bool canSave() const;

    /** @brief Leaves the game, asking first if there are unsaved moves. */
    void requestLeave(Destination destination);

    /** @brief Handles input while a dialog is open. */
    void updateDialog();

    /** @brief Saves to this game's slot or an empty one, or asks for one. */
    void saveAndLeave();

    /** @brief Saves to a slot, then leaves if it worked. */
    void saveToSlotAndLeave(int slot);

    /** @brief Deletes the save of a game that is now finished. */
    void deleteFinishedSave();

    /** @brief Plays a legal move for either player. */
    void playMove(const Move& move);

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
    std::time_t createdAt_;
    std::optional<int> slot_;  ///< Slot of a loaded game.
    SaveSlots saves_;          ///< Shown when choosing a game to replace.
    bool hasUnsavedMoves_ = false;
    bool hasSaveFailed_ = false;
    Dialog dialog_ = Dialog::None;
    Destination destination_ = Destination::Menu;
    bool isLeaving_ = false;
    std::future<Move> computerMove_;  ///< Valid only while it is thinking.
    double thinkingStart_ = 0.0;      ///< In seconds since the program began.
};
