#include "ui/GameScreen.h"

#include "game/GameRules.h"
#include "ui/InputHandler.h"
#include "ui/Renderer.h"

GameScreen::GameScreen(const GameSettings& settings)
    : settings_(settings), state_(GameState::initial()) {}

void GameScreen::update() {
    // TODO (Member 5): play the current turn:
    //   - person: turn a click into a move, check it, then apply it or show an
    //     "invalid move" message
    //   - computer: run AIPlayer::chooseMove() on a background thread, so the
    //     window keeps responding, and apply the move when it is ready
    //   - handle the reset and menu buttons
}

void GameScreen::draw() const {
    drawBoard(state_, layout_);

    // TODO (Member 5): draw the legal moves, the wall preview, whose turn it
    // is, the walls left for each player, messages, the winner and the buttons.
}

void GameScreen::reset() {
    // TODO (Member 5): return to the starting position and clear any message.
    // Ignore the result if the computer is still thinking.
}

bool GameScreen::shouldReturnToMenu() const {
    return false;  // placeholder
}
