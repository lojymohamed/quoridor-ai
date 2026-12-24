#include "ui/Renderer.h"

namespace {

constexpr int kButtonFontSize = 20;
constexpr float kButtonRoundness = 0.3f;
constexpr int kButtonCornerSegments = 8;

}  // namespace

void drawButton(const Rectangle& bounds, const char* label, ButtonStyle style,
                bool isHovered) {
    Color background = kSecondaryButtonColor;
    Color text = kTextColor;
    if (style == ButtonStyle::Primary) {
        background = isHovered ? kPrimaryButtonHoverColor : kPrimaryButtonColor;
        text = kPrimaryButtonTextColor;
    } else if (style == ButtonStyle::Danger) {
        background = isHovered ? kDangerButtonHoverColor : kDangerButtonColor;
        text = kDangerButtonTextColor;
    } else if (style == ButtonStyle::Dark) {
        background = isHovered ? kPanelColor : kBackgroundColor;
    } else if (style == ButtonStyle::Disabled) {
        background = kPanelColor;
        text = kDisabledTextColor;
    } else if (isHovered) {
        background = kSecondaryButtonHoverColor;
    }

    DrawRectangleRounded(bounds, kButtonRoundness, kButtonCornerSegments,
                         background);

    const int textWidth = MeasureText(label, kButtonFontSize);
    const float textX = bounds.x + (bounds.width - textWidth) / 2;
    const float textY = bounds.y + (bounds.height - kButtonFontSize) / 2;
    DrawText(label, static_cast<int>(textX), static_cast<int>(textY),
             kButtonFontSize, text);
}
