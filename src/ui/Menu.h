#pragma once

#include <optional>

#include "ai/AIPlayer.h"

/** @brief Who plays against whom. */
enum class GameMode { HumanVsHuman, HumanVsComputer };

/** @brief Options chosen in the menu before a game starts. */
struct GameSettings {
    GameMode mode = GameMode::HumanVsHuman;
    Difficulty difficulty = Difficulty::Easy;  ///< Ignored in HumanVsHuman.
};

/** @brief Main menu, where the user chooses the game mode and difficulty. */
class Menu {
public:
    /**
     * @brief Handles input for one frame.
     *
     * @return The chosen settings once the user starts a game, or std::nullopt
     *         while the menu is still open.
     */
    std::optional<GameSettings> update();

    /** @brief Draws the menu. Call between BeginDrawing() and EndDrawing(). */
    void draw() const;

private:
    GameSettings settings_;
};
