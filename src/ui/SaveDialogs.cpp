#include "ui/SaveDialogs.h"

#include <array>
#include <ctime>
#include <string>

#include "raylib.h"
#include "ui/InputHandler.h"
#include "ui/Renderer.h"

namespace {

struct LeaveOption {
    LeaveChoice choice;
    const char* label;
    ButtonStyle style;
};

constexpr int kLeaveOptionCount = 3;
constexpr std::array<LeaveOption, kLeaveOptionCount> kLeaveOptions{{
    {LeaveChoice::Save, "Save", ButtonStyle::Primary},
    {LeaveChoice::LeaveWithoutSaving, "Leave without saving",
     ButtonStyle::Secondary},
    {LeaveChoice::Cancel, "Cancel", ButtonStyle::Secondary},
}};

// One row for each slot, then the cancel button.
constexpr int kSlotRowCount = kSaveSlotCount + 1;

constexpr float kDialogWidth = 620.0f;
constexpr float kDialogPadding = 30.0f;
constexpr float kDialogRoundness = 0.05f;
constexpr float kRowsTop = 120.0f;
constexpr float kRowHeight = 60.0f;
constexpr float kRowGap = 12.0f;
constexpr float kRowRoundness = 0.2f;
constexpr int kCornerSegments = 8;
constexpr float kBackdropOpacity = 0.8f;

constexpr int kTitleFontSize = 30;
constexpr int kTextFontSize = 20;
constexpr int kTitleOffset = 30;
constexpr int kHintOffset = 74;
constexpr int kSlotPadding = 16;
constexpr int kSlotNameOffset = 8;
constexpr int kSlotSettingsOffset = 32;
constexpr float kDeleteButtonWidth = 90.0f;
constexpr float kDeleteButtonHeight = 36.0f;

Rectangle dialogBounds(int rowCount) {
    const float height = kRowsTop + rowCount * kRowHeight +
                         (rowCount - 1) * kRowGap + kDialogPadding;
    return {(kWindowWidth - kDialogWidth) / 2, (kWindowHeight - height) / 2,
            kDialogWidth, height};
}

Rectangle rowBounds(int index, int rowCount) {
    const Rectangle dialog = dialogBounds(rowCount);
    return {dialog.x + kDialogPadding,
            dialog.y + kRowsTop + index * (kRowHeight + kRowGap),
            dialog.width - 2 * kDialogPadding, kRowHeight};
}

Rectangle deleteButtonBounds(int slot) {
    const Rectangle row = rowBounds(slot, kSlotRowCount);
    const float margin = (row.height - kDeleteButtonHeight) / 2;
    return {row.x + row.width - margin - kDeleteButtonWidth, row.y + margin,
            kDeleteButtonWidth, kDeleteButtonHeight};
}

void drawCenteredText(const char* text, float y, int fontSize, Color color) {
    const int width = MeasureText(text, fontSize);
    DrawText(text, (kWindowWidth - width) / 2, static_cast<int>(y), fontSize,
             color);
}

void drawDialog(const char* title, const char* hint, int rowCount) {
    DrawRectangle(0, 0, kWindowWidth, kWindowHeight,
                  Fade(kBackgroundColor, kBackdropOpacity));

    const Rectangle dialog = dialogBounds(rowCount);
    DrawRectangleRounded(dialog, kDialogRoundness, kCornerSegments,
                         kPanelColor);
    drawCenteredText(title, dialog.y + kTitleOffset, kTitleFontSize,
                     kTextColor);
    drawCenteredText(hint, dialog.y + kHintOffset, kTextFontSize,
                     kMutedTextColor);
}

std::string settingsText(const GameSettings& settings) {
    std::string text = modeName(settings.mode);
    if (settings.mode == GameMode::HumanVsComputer) {
        text += std::string(", ") + difficultyName(settings.difficulty);
    }
    return text;
}

std::string dateText(std::time_t time) {
    const std::tm* local = std::localtime(&time);
    char text[32] = "";
    if (local != nullptr) {
        std::strftime(text, sizeof(text), "%d %b, %H:%M", local);
    }
    return text;
}

void drawSaveSlot(int slot, const std::optional<SavedGame>& save,
                  bool canDelete, bool isConfirmingDelete) {
    const Rectangle row = rowBounds(slot, kSlotRowCount);
    Color background = kGapColor;
    if (save) {
        background = isHovered(row) ? kSecondaryButtonHoverColor
                                    : kSecondaryButtonColor;
    }
    DrawRectangleRounded(row, kRowRoundness, kCornerSegments, background);

    const int left = static_cast<int>(row.x) + kSlotPadding;
    const int top = static_cast<int>(row.y);
    DrawText(TextFormat("Slot %i", slot + 1), left, top + kSlotNameOffset,
             kTextFontSize, save ? kTextColor : kDisabledTextColor);
    if (!save) {
        DrawText("Empty", left, top + kSlotSettingsOffset, kTextFontSize,
                 kDisabledTextColor);
        return;
    }

    DrawText(settingsText(save->settings).c_str(), left,
             top + kSlotSettingsOffset, kTextFontSize, kMutedTextColor);

    float contentRight = row.x + row.width;
    if (canDelete) {
        const Rectangle button = deleteButtonBounds(slot);
        drawButton(button, isConfirmingDelete ? "Sure?" : "Delete",
                   isConfirmingDelete ? ButtonStyle::Danger : ButtonStyle::Dark,
                   isHovered(button));
        contentRight = button.x;
    }

    const std::string date = dateText(save->createdAt);
    const int dateWidth = MeasureText(date.c_str(), kTextFontSize);
    const int right = static_cast<int>(contentRight) - kSlotPadding;
    DrawText(date.c_str(), right - dateWidth,
             top + static_cast<int>(kRowHeight - kTextFontSize) / 2,
             kTextFontSize, kWallColor);
}

}  // namespace

std::optional<LeaveChoice> clickedLeaveChoice() {
    for (int i = 0; i < kLeaveOptionCount; ++i) {
        if (isClicked(rowBounds(i, kLeaveOptionCount))) {
            return kLeaveOptions[i].choice;
        }
    }
    return std::nullopt;
}

void drawLeaveDialog(const char* hint) {
    drawDialog("Save this game?", hint, kLeaveOptionCount);
    for (int i = 0; i < kLeaveOptionCount; ++i) {
        const Rectangle row = rowBounds(i, kLeaveOptionCount);
        drawButton(row, kLeaveOptions[i].label, kLeaveOptions[i].style,
                   isHovered(row));
    }
}

std::optional<int> clickedSaveSlot(const SaveSlots& saves) {
    for (int slot = 0; slot < kSaveSlotCount; ++slot) {
        if (saves[slot] && isClicked(rowBounds(slot, kSlotRowCount))) {
            return slot;
        }
    }
    return std::nullopt;
}

bool isSaveSlotsCancelled() {
    return isClicked(rowBounds(kSaveSlotCount, kSlotRowCount));
}

void drawSaveSlotsDialog(const char* title, const char* hint,
                         const SaveSlots& saves, bool canDelete,
                         std::optional<int> slotToDelete) {
    drawDialog(title, hint, kSlotRowCount);
    for (int slot = 0; slot < kSaveSlotCount; ++slot) {
        drawSaveSlot(slot, saves[slot], canDelete, slotToDelete == slot);
    }
    const Rectangle cancelRow = rowBounds(kSaveSlotCount, kSlotRowCount);
    drawButton(cancelRow, "Cancel", ButtonStyle::Secondary,
               isHovered(cancelRow));
}

std::optional<int> clickedDeleteButton(const SaveSlots& saves) {
    for (int slot = 0; slot < kSaveSlotCount; ++slot) {
        if (saves[slot] && isClicked(deleteButtonBounds(slot))) {
            return slot;
        }
    }
    return std::nullopt;
}
