#include "ui/GameScreen.h"

#include <chrono>
#include <cmath>
#include <optional>
#include <thread>
#include <utility>

#include "ai/AIPlayer.h"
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
constexpr int kMessageY = 430;

constexpr int kPlayerDotRadius = 9;
constexpr int kPlayerNameOffset = 30;
constexpr int kWallBarWidth = 8;
constexpr int kWallBarHeight = 20;
constexpr int kWallBarStep = 20;

constexpr float kBannerHeight = 130.0f;
constexpr float kBannerBorder = 4.0f;
constexpr int kBannerFontSize = 50;
constexpr float kFinishedBoardOpacity = 0.6f;

// In seconds. Without it, fast levels would move too quickly to follow.
constexpr double kMinThinkingTime = 0.5;

constexpr double kPulseDuration = 1.2;  // In seconds.
constexpr float kPulseMaxRadius = 11.0f;
constexpr float kPulseMinScale = 0.6f;

const char* playerName(PlayerId player, GameMode mode) {
    const bool isPlayerOne = player == PlayerId::One;
    if (mode == GameMode::HumanVsComputer) {
        return isPlayerOne ? "You" : "Computer";
    }
    return isPlayerOne ? "Player 1" : "Player 2";
}

const char* winnerText(PlayerId winner, GameMode mode) {
    const bool isPlayerOne = winner == PlayerId::One;
    if (mode == GameMode::HumanVsComputer) {
        return isPlayerOne ? "You win!" : "Computer wins!";
    }
    return isPlayerOne ? "Player 1 wins!" : "Player 2 wins!";
}

Color playerColor(PlayerId player) {
    return player == PlayerId::One ? kPlayerOneColor : kPlayerTwoColor;
}

std::optional<Move> moveAt(const Vector2& mouse, const BoardLayout& layout) {
    if (const auto square = squareAt(mouse, layout)) {
        return Move::movePawn(*square);
    }
    if (const auto wall = wallSlotAt(mouse, layout)) {
        return Move::placeWall(*wall);
    }
    return std::nullopt;
}

// The thread is detached so that leaving or resetting the game never waits for
// a slow search. It works on its own copy of the state, so an abandoned search
// cannot affect the game.
std::future<Move> startThinking(const GameState& state,
                                Difficulty difficulty) {
    std::packaged_task<Move()> search([state, difficulty] {
        return createAIPlayer(difficulty)->chooseMove(state);
    });
    std::future<Move> move = search.get_future();
    std::thread(std::move(search)).detach();
    return move;
}

void drawPlayerLabel(PlayerId player, GameMode mode, int y) {
    DrawCircle(kContentLeft + kPlayerDotRadius, y + kTextFontSize / 2,
               kPlayerDotRadius, playerColor(player));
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

void drawMessage(bool isInvalidMove) {
    if (isInvalidMove) {
        DrawText("Invalid move", kContentLeft, kMessageY, kTextFontSize,
                 kIllegalWallColor);
        return;
    }
    DrawText("Move your pawn", kContentLeft, kMessageY, kTextFontSize,
             kMutedTextColor);
    DrawText("or place a wall", kContentLeft, kMessageY + kLineHeight,
             kTextFontSize, kMutedTextColor);
}

// Moves smoothly from kPulseMinScale to 1 and back, once per kPulseDuration.
float pulseScale() {
    const double wave = std::sin(2.0 * PI * GetTime() / kPulseDuration);
    const double progress = (wave + 1.0) / 2.0;
    return static_cast<float>(kPulseMinScale +
                              (1.0 - kPulseMinScale) * progress);
}

void drawThinkingMessage(PlayerId player) {
    const float scale = pulseScale();
    const Vector2 center{kContentLeft + kPulseMaxRadius,
                         kMessageY + kTextFontSize / 2.0f};
    DrawCircleV(center, kPulseMaxRadius * scale,
                Fade(playerColor(player), scale));
    DrawText("Thinking", kContentLeft + kPlayerNameOffset, kMessageY,
             kTextFontSize, kMutedTextColor);
}

void drawWinner(PlayerId winner, GameMode mode, const BoardLayout& layout) {
    const float size = boardSize(layout);
    DrawRectangleRec({layout.left, layout.top, size, size},
                     Fade(kBackgroundColor, kFinishedBoardOpacity));

    const Rectangle banner{layout.left,
                           layout.top + (size - kBannerHeight) / 2, size,
                           kBannerHeight};
    DrawRectangleRec(banner, kPanelColor);
    DrawRectangleLinesEx(banner, kBannerBorder, playerColor(winner));

    const char* text = winnerText(winner, mode);
    const int textWidth = MeasureText(text, kBannerFontSize);
    const float textX = banner.x + (banner.width - textWidth) / 2;
    const float textY = banner.y + (banner.height - kBannerFontSize) / 2;
    DrawText(text, static_cast<int>(textX), static_cast<int>(textY),
             kBannerFontSize, kTextColor);
}

// Once the game is over, the panel shows the winner instead of the turn.
void drawPanel(const GameState& state, GameMode mode,
               std::optional<PlayerId> winner) {
    DrawRectangleRounded(kPanel, kPanelRoundness, kPanelCornerSegments,
                         kPanelColor);
    DrawText(kWindowTitle, kContentLeft, kTitleY, kTitleFontSize, kTextColor);

    DrawText(winner ? "Winner" : "Turn", kContentLeft, kTurnY, kTextFontSize,
             kMutedTextColor);
    drawPlayerLabel(winner.value_or(state.currentPlayer), mode,
                    kTurnY + kLineHeight);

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

    if (getWinner(state_)) {
        return;
    }
    if (isComputerTurn()) {
        playComputerTurn();
    } else {
        playClickedMove();
    }
}

void GameScreen::draw() const {
    const std::optional<PlayerId> winner = getWinner(state_);

    drawBoard(state_, layout_);
    drawPanel(state_, settings_.mode, winner);
    if (winner) {
        drawWinner(*winner, settings_.mode, layout_);
        return;
    }

    if (isComputerTurn()) {
        drawThinkingMessage(state_.currentPlayer);
        return;
    }

    drawLegalMoves(getLegalPawnMoves(state_), playerColor(state_.currentPlayer),
                   layout_);
    if (const auto wall = wallSlotAt(GetMousePosition(), layout_)) {
        drawWallPreview(*wall, canPlaceWall(state_, *wall), layout_);
    }
    drawMessage(showInvalidMove_);
}

void GameScreen::reset() {
    state_ = GameState::initial();
    showInvalidMove_ = false;
    computerMove_ = {};  // Ignores the result of a search still running.
}

bool GameScreen::shouldReturnToMenu() const {
    return shouldReturnToMenu_;
}

void GameScreen::playClickedMove() {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }
    const std::optional<Move> move = moveAt(GetMousePosition(), layout_);
    if (!move) {
        return;
    }

    showInvalidMove_ = !isLegalMove(state_, *move);
    if (!showInvalidMove_) {
        applyMove(state_, *move);
    }
}

bool GameScreen::isComputerTurn() const {
    return settings_.mode == GameMode::HumanVsComputer &&
           state_.currentPlayer == PlayerId::Two;
}

void GameScreen::playComputerTurn() {
    if (!computerMove_.valid()) {
        computerMove_ = startThinking(state_, settings_.difficulty);
        thinkingStart_ = GetTime();
        return;
    }

    const bool isReady = computerMove_.wait_for(std::chrono::seconds(0)) ==
                         std::future_status::ready;
    const bool hasWaited = GetTime() - thinkingStart_ >= kMinThinkingTime;
    if (isReady && hasWaited) {
        applyMove(state_, computerMove_.get());
    }
}
