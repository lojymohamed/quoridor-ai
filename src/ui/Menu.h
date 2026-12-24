#pragma once

#include <optional>

#include "ui/GameSettings.h"
#include "ui/SaveGame.h"

/** @brief The game the user chose to play. */
struct MenuChoice {
    GameSettings settings;    ///< Used only for a new game.
    std::optional<int> slot;  ///< Save slot to load, or empty for a new game.
};

/** @brief Main menu, where the user starts a new game or loads a saved one. */
class Menu {
public:
    /** @brief Opens the menu and looks for saved games. */
    Menu();

    /**
     * @brief Handles input for one frame.
     *
     * @return The game to play once the user chooses one, or std::nullopt while
     *         the menu is still open.
     */
    std::optional<MenuChoice> update();

    /** @brief Draws the menu. Call between BeginDrawing() and EndDrawing(). */
    void draw() const;

    /** @brief Looks for saved games again. Call when returning to the menu. */
    void refreshSaves();

private:
    /** @brief Handles input while the list of saved games is open. */
    std::optional<MenuChoice> updateSaveSlots();

    /** @brief Deletes the game if its button is clicked again. */
    void confirmDelete(int slot);

    GameSettings settings_;
    SaveSlots saves_;
    bool hasSaves_ = false;
    bool isChoosingSave_ = false;
    std::optional<int> slotToDelete_;  ///< Set after the first click.
};
