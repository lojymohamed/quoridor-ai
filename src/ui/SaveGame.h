#pragma once

#include <array>
#include <ctime>
#include <optional>

#include "game/GameState.h"
#include "ui/GameSettings.h"

/** @brief Number of games that can be saved at the same time. */
inline constexpr int kSaveSlotCount = 3;

/** @brief Everything needed to continue a game later. */
struct SavedGame {
    GameSettings settings;
    GameState state;
    std::time_t createdAt = 0;  ///< When the game was started.
};

/** @brief The saved game in each slot, or std::nullopt if it is empty. */
using SaveSlots = std::array<std::optional<SavedGame>, kSaveSlotCount>;

/**
 * @brief Reads every save slot.
 *
 * A file that is damaged, or that describes an impossible position, counts as
 * an empty slot.
 */
SaveSlots loadSaveSlots();

/**
 * @brief Saves a game, replacing any game already in the slot.
 *
 * @param slot Slot number, starting from 0.
 * @param game Unfinished game to save.
 * @return true if the file was written, false otherwise.
 */
bool saveGame(int slot, const SavedGame& game);

/** @brief Empties a save slot. */
void deleteSavedGame(int slot);
