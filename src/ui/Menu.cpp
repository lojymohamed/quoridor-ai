#include "ui/Menu.h"

#include <algorithm>
#include <array>

#include "raylib.h"
#include "ui/InputHandler.h"
#include "ui/Renderer.h"
#include "ui/SaveDialogs.h"

namespace {

constexpr int kModeCount = 2;
constexpr std::array<GameMode, kModeCount> kModes{
    GameMode::HumanVsHuman, GameMode::HumanVsComputer};

constexpr int kDifficultyCount = 3;
constexpr std::array<Difficulty, kDifficultyCount> kDifficulties{
    Difficulty::Easy, Difficulty::Medium, Difficulty::Hard};

constexpr int kTitleFontSize = 72;
constexpr int kTitleY = 140;

constexpr float kButtonWidth = 200.0f;
constexpr float kButtonHeight = 56.0f;
constexpr float kButtonGap = 20.0f;
constexpr float kModeRowY = 290.0f;
constexpr float kDifficultyRowY = 380.0f;
constexpr float kStartRowY = 500.0f;
constexpr float kLoadRowY = 610.0f;

constexpr int kSeparatorWidth = 420;
constexpr int kSeparatorY = 582;
constexpr int kDashWidth = 12;
constexpr int kDashStep = 24;
constexpr int kDashHeight = 2;

// update() and draw() both get button positions from here, so clicks always
// match what is drawn.
Rectangle buttonInRow(int index, int count, float y) {
    const float rowWidth = count * kButtonWidth + (count - 1) * kButtonGap;
    const float rowLeft = (kWindowWidth - rowWidth) / 2;
    const float x = rowLeft + index * (kButtonWidth + kButtonGap);
    return {x, y, kButtonWidth, kButtonHeight};
}

void drawOption(const Rectangle& bounds, const char* label, bool isSelected) {
    const ButtonStyle style =
        isSelected ? ButtonStyle::Primary : ButtonStyle::Secondary;
    drawButton(bounds, label, style, isHovered(bounds));
}

void drawSeparator() {
    const int left = (kWindowWidth - kSeparatorWidth) / 2;
    for (int x = 0; x < kSeparatorWidth; x += kDashStep) {
        DrawRectangle(left + x, kSeparatorY, kDashWidth, kDashHeight,
                      kDisabledTextColor);
    }
}

}  // namespace

Menu::Menu() {
    refreshSaves();
}

void Menu::refreshSaves() {
    saves_ = loadSaveSlots();
    hasSaves_ = std::any_of(saves_.begin(), saves_.end(),
                            [](const auto& save) { return save.has_value(); });
}

std::optional<MenuChoice> Menu::update() {
    if (isChoosingSave_) {
        return updateSaveSlots();
    }

    for (int i = 0; i < kModeCount; ++i) {
        if (isClicked(buttonInRow(i, kModeCount, kModeRowY))) {
            settings_.mode = kModes[i];
        }
    }

    if (settings_.mode == GameMode::HumanVsComputer) {
        for (int i = 0; i < kDifficultyCount; ++i) {
            if (isClicked(buttonInRow(i, kDifficultyCount, kDifficultyRowY))) {
                settings_.difficulty = kDifficulties[i];
            }
        }
    }

    if (hasSaves_ && isClicked(buttonInRow(0, 1, kLoadRowY))) {
        isChoosingSave_ = true;
    }
    if (isClicked(buttonInRow(0, 1, kStartRowY))) {
        return MenuChoice{settings_, std::nullopt};
    }
    return std::nullopt;
}

std::optional<MenuChoice> Menu::updateSaveSlots() {
    if (slotToDelete_) {
        confirmDelete(*slotToDelete_);
        return std::nullopt;
    }
    if (const auto slot = clickedDeleteButton(saves_)) {
        slotToDelete_ = slot;
        return std::nullopt;
    }
    if (isSaveSlotsCancelled()) {
        isChoosingSave_ = false;
    }
    if (const auto slot = clickedSaveSlot(saves_)) {
        isChoosingSave_ = false;
        return MenuChoice{settings_, slot};
    }
    return std::nullopt;
}

void Menu::confirmDelete(int slot) {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }
    // A click anywhere else only cancels, so it cannot load a game by mistake.
    if (clickedDeleteButton(saves_) == slot) {
        deleteSavedGame(slot);
        refreshSaves();
        isChoosingSave_ = hasSaves_;  // Close the list once it is empty.
    }
    slotToDelete_.reset();
}

void Menu::draw() const {
    const int titleWidth = MeasureText(kWindowTitle, kTitleFontSize);
    DrawText(kWindowTitle, (kWindowWidth - titleWidth) / 2, kTitleY,
             kTitleFontSize, kTextColor);

    for (int i = 0; i < kModeCount; ++i) {
        drawOption(buttonInRow(i, kModeCount, kModeRowY), modeName(kModes[i]),
                   settings_.mode == kModes[i]);
    }

    if (settings_.mode == GameMode::HumanVsComputer) {
        for (int i = 0; i < kDifficultyCount; ++i) {
            drawOption(buttonInRow(i, kDifficultyCount, kDifficultyRowY),
                       difficultyName(kDifficulties[i]),
                       settings_.difficulty == kDifficulties[i]);
        }
    }

    const Rectangle startButton = buttonInRow(0, 1, kStartRowY);
    drawButton(startButton, "Start game", ButtonStyle::Primary,
               isHovered(startButton));

    drawSeparator();

    const Rectangle loadButton = buttonInRow(0, 1, kLoadRowY);
    drawButton(loadButton, "Load game",
               hasSaves_ ? ButtonStyle::Secondary : ButtonStyle::Disabled,
               isHovered(loadButton));

    if (isChoosingSave_) {
        drawSaveSlotsDialog("Load game", "Choose a game to continue.", saves_,
                            true, slotToDelete_);
    }
}
