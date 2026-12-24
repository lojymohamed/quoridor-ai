#pragma once

#include "ai/AIPlayer.h"

/** @brief Who plays against whom. */
enum class GameMode { HumanVsHuman, HumanVsComputer };

/** @brief Options chosen in the menu before a game starts. */
struct GameSettings {
    GameMode mode = GameMode::HumanVsHuman;
    Difficulty difficulty = Difficulty::Easy;  ///< Ignored in HumanVsHuman.
};

/** @brief Returns the name of a mode, as shown to the user. */
const char* modeName(GameMode mode);

/** @brief Returns the name of a difficulty level, as shown to the user. */
const char* difficultyName(Difficulty difficulty);
