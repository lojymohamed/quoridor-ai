#pragma once

#include <optional>

#include "ui/SaveGame.h"

/** @brief Answers to the question asked before leaving a game. */
enum class LeaveChoice { Save, LeaveWithoutSaving, Cancel };

/** @brief Returns the answer clicked this frame, if any. */
std::optional<LeaveChoice> clickedLeaveChoice();

/**
 * @brief Draws the question asked before leaving an unfinished game.
 *
 * @param hint Text shown under the question.
 */
void drawLeaveDialog(const char* hint);

/**
 * @brief Returns the saved game clicked this frame, if any.
 *
 * @param saves Saved games shown in the list. Empty slots cannot be clicked.
 * @return Slot number, starting from 0.
 */
std::optional<int> clickedSaveSlot(const SaveSlots& saves);

/** @brief Checks whether the list of saved games was cancelled this frame. */
bool isSaveSlotsCancelled();

/**
 * @brief Draws the list of saved games.
 *
 * @param title Main text at the top.
 * @param hint  Text shown under the title.
 * @param saves Saved games to list.
 * @param canDelete Whether each saved game has a delete button.
 * @param slotToDelete Slot whose delete button asks for a second click, if any.
 */
void drawSaveSlotsDialog(const char* title, const char* hint,
                         const SaveSlots& saves, bool canDelete,
                         std::optional<int> slotToDelete = std::nullopt);

/**
 * @brief Returns the saved game whose delete button was clicked, if any.
 *
 * The button lies on top of the saved game, so check it before
 * clickedSaveSlot().
 *
 * @param saves Saved games shown in the list.
 * @return Slot number, starting from 0.
 */
std::optional<int> clickedDeleteButton(const SaveSlots& saves);
