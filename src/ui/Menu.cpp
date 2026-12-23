#include "ui/Menu.h"

#include <array>

#include "raylib.h"
#include "ui/Renderer.h"

namespace {

struct ModeOption {
    GameMode mode;
    const char* label;
};

struct DifficultyOption {
    Difficulty difficulty;
    const char* label;
};

constexpr int kModeCount = 2;
constexpr std::array<ModeOption, kModeCount> kModes{{
    {GameMode::HumanVsHuman, "Two players"},
    {GameMode::HumanVsComputer, "Vs computer"},
}};

constexpr int kDifficultyCount = 3;
constexpr std::array<DifficultyOption, kDifficultyCount> kDifficulties{{
    {Difficulty::Easy, "Easy"},
    {Difficulty::Medium, "Medium"},
    {Difficulty::Hard, "Hard"},
}};

constexpr int kTitleFontSize = 72;
constexpr int kTitleY = 140;

constexpr float kButtonWidth = 200.0f;
constexpr float kButtonHeight = 56.0f;
constexpr float kButtonGap = 20.0f;
constexpr float kModeRowY = 290.0f;
constexpr float kDifficultyRowY = 380.0f;
constexpr float kStartRowY = 500.0f;

// update() and draw() both get button positions from here, so clicks always
// match what is drawn.
Rectangle buttonInRow(int index, int count, float y) {
    const float rowWidth = count * kButtonWidth + (count - 1) * kButtonGap;
    const float rowLeft = (kWindowWidth - rowWidth) / 2;
    const float x = rowLeft + index * (kButtonWidth + kButtonGap);
    return {x, y, kButtonWidth, kButtonHeight};
}

bool isHovered(const Rectangle& bounds) {
    return CheckCollisionPointRec(GetMousePosition(), bounds);
}

bool isClicked(const Rectangle& bounds) {
    return isHovered(bounds) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void drawOption(const Rectangle& bounds, const char* label, bool isSelected) {
    const ButtonStyle style =
        isSelected ? ButtonStyle::Primary : ButtonStyle::Secondary;
    drawButton(bounds, label, style, isHovered(bounds));
}

}  // namespace

std::optional<GameSettings> Menu::update() {
    for (int i = 0; i < kModeCount; ++i) {
        if (isClicked(buttonInRow(i, kModeCount, kModeRowY))) {
            settings_.mode = kModes[i].mode;
        }
    }

    if (settings_.mode == GameMode::HumanVsComputer) {
        for (int i = 0; i < kDifficultyCount; ++i) {
            if (isClicked(buttonInRow(i, kDifficultyCount, kDifficultyRowY))) {
                settings_.difficulty = kDifficulties[i].difficulty;
            }
        }
    }

    if (isClicked(buttonInRow(0, 1, kStartRowY))) {
        return settings_;
    }
    return std::nullopt;
}

void Menu::draw() const {
    const int titleWidth = MeasureText(kWindowTitle, kTitleFontSize);
    DrawText(kWindowTitle, (kWindowWidth - titleWidth) / 2, kTitleY,
             kTitleFontSize, kTextColor);

    for (int i = 0; i < kModeCount; ++i) {
        drawOption(buttonInRow(i, kModeCount, kModeRowY), kModes[i].label,
                   settings_.mode == kModes[i].mode);
    }

    if (settings_.mode == GameMode::HumanVsComputer) {
        for (int i = 0; i < kDifficultyCount; ++i) {
            drawOption(buttonInRow(i, kDifficultyCount, kDifficultyRowY),
                       kDifficulties[i].label,
                       settings_.difficulty == kDifficulties[i].difficulty);
        }
    }

    const Rectangle startButton = buttonInRow(0, 1, kStartRowY);
    drawButton(startButton, "Start game", ButtonStyle::Primary,
               isHovered(startButton));
}
