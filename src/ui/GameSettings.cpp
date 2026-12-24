#include "ui/GameSettings.h"

const char* modeName(GameMode mode) {
    return mode == GameMode::HumanVsHuman ? "Two players" : "Vs computer";
}

const char* difficultyName(Difficulty difficulty) {
    switch (difficulty) {
        case Difficulty::Easy:
            return "Easy";
        case Difficulty::Medium:
            return "Medium";
        case Difficulty::Hard:
            return "Hard";
    }
    return "";
}
