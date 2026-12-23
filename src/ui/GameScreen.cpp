#include "ui/GameScreen.h"

#include "game/GameRules.h"
#include "ui/InputHandler.h"
#include "ui/Renderer.h"

namespace {

constexpr Rectangle kPanel{742.0f, 30.0f, 228.0f, 692.0f};
constexpr float kPanelRoundness = 0.05f;
constexpr int kPanelCornerSegments = 8;

constexpr int kContentLeft = 762;
constexpr int kContentWidth = 188;
constexpr Rectangle kResetButton{kContentLeft, 586.0f, kContentWidth, 50.0f};
constexpr Rectangle kMenuButton{kContentLeft, 650.0f, kContentWidth, 50.0f};

constexpr int kTitleFontSize = 30;
constexpr int kTextFontSize = 20;
constexpr int kTitleY = 54;
constexpr int kTurnY = 120;
constexpr int kWallsY = 210;
constexpr int kLineHeight = 32;
constexpr int kPlayerWallsHeight = 76;

constexpr int kPlayerDotRadius = 9;
constexpr int kPlayerNameOffset = 30;
constexpr int kWallBarWidth = 8;
constexpr int kWallBarHeight = 20;
constexpr int kWallBarStep = 20;

const char* playerName(PlayerId player, GameMode mode) {
    const bool isPlayerOne = player == PlayerId::One;
    if (mode == GameMode::HumanVsComputer) {
        return isPlayerOne ? "You" : "Computer";
    }
    return isPlayerOne ? "Player 1" : "Player 2";
}

void drawPlayerLabel(PlayerId player, GameMode mode, int y) {
    const Color color =
        player == PlayerId::One ? kPlayerOneColor : kPlayerTwoColor;
    DrawCircle(kContentLeft + kPlayerDotRadius, y + kTextFontSize / 2,
               kPlayerDotRadius, color);
    DrawText(playerName(player, mode), kContentLeft + kPlayerNameOffset, y,
             kTextFontSize, kTextColor);
}

void drawWallsLeft(PlayerId player, int wallsLeft, GameMode mode, int y) {
    drawPlayerLabel(player, mode, y);

    const char* count = TextFormat("%i", wallsLeft);
    const int countWidth = MeasureText(count, kTextFontSize);
    DrawText(count, kContentLeft + kContentWidth - countWidth, y,
             kTextFontSize, kTextColor);

    for (int i = 0; i < kWallsPerPlayer; ++i) {
        DrawRectangle(kContentLeft + i * kWallBarStep, y + kLineHeight,
                      kWallBarWidth, kWallBarHeight,
                      i < wallsLeft ? kWallColor : kSquareColor);
    }
}

void drawPanel(const GameState& state, GameMode mode) {
    DrawRectangleRounded(kPanel, kPanelRoundness, kPanelCornerSegments,
                         kPanelColor);
    DrawText(kWindowTitle, kContentLeft, kTitleY, kTitleFontSize, kTextColor);

    DrawText("Turn", kContentLeft, kTurnY, kTextFontSize, kMutedTextColor);
    drawPlayerLabel(state.currentPlayer, mode, kTurnY + kLineHeight);

    DrawText("Walls left", kContentLeft, kWallsY, kTextFontSize,
             kMutedTextColor);
    const int firstPlayerY = kWallsY + kLineHeight;
    drawWallsLeft(PlayerId::One, state.player(PlayerId::One).wallsLeft, mode,
                  firstPlayerY);
    drawWallsLeft(PlayerId::Two, state.player(PlayerId::Two).wallsLeft, mode,
                  firstPlayerY + kPlayerWallsHeight);

    drawButton(kResetButton, "Reset game", ButtonStyle::Primary,
               isHovered(kResetButton));
    drawButton(kMenuButton, "Main menu", ButtonStyle::Secondary,
               isHovered(kMenuButton));
}

}  // namespace

GameScreen::GameScreen(const GameSettings& settings)
    : settings_(settings), state_(GameState::initial()) {}

void GameScreen::update() {
    if (isClicked(kResetButton)) {
        reset();
        return;
    }
    if (isClicked(kMenuButton)) {
        shouldReturnToMenu_ = true;
        return;
    }

    // TODO (Member 5): play the current turn:
    //   - person: turn a click into a move, check it, then apply it or show an
    //     "invalid move" message
    //   - computer: run AIPlayer::chooseMove() on a background thread, so the
    //     window keeps responding, and apply the move when it is ready
}

void GameScreen::draw() const {
    drawBoard(state_, layout_);
    drawLegalMoves(getLegalPawnMoves(state_), layout_);
    if (const auto wall = wallSlotAt(GetMousePosition(), layout_)) {
        drawWallPreview(*wall, canPlaceWall(state_, *wall), layout_);
    }
    drawPanel(state_, settings_.mode);

    // TODO (Member 5): draw messages and the winner.
}

void GameScreen::reset() {
    state_ = GameState::initial();

    // TODO (Member 5): clear any message, and ignore the result if the computer
    // is still thinking.
}

bool GameScreen::shouldReturnToMenu() const {
    return shouldReturnToMenu_;
}
