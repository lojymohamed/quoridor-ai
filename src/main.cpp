#include <optional>

#include "raylib.h"
#include "ui/GameScreen.h"
#include "ui/Menu.h"
#include "ui/Renderer.h"
#include "ui/SaveGame.h"

namespace {

void startGame(const MenuChoice& choice, std::optional<GameScreen>& game) {
    if (!choice.slot) {
        game.emplace(choice.settings);
        return;
    }
    const SaveSlots saves = loadSaveSlots();
    if (const auto& save = saves[*choice.slot]) {
        game.emplace(*save, *choice.slot);
    }
}

}  // namespace

int main() {
    InitWindow(kWindowWidth, kWindowHeight, kWindowTitle);
    SetTargetFPS(kTargetFps);

    Menu menu;
    std::optional<GameScreen> game;  // Empty while the menu is open.
    bool isRunning = true;

    while (isRunning) {
        const bool isCloseRequested = WindowShouldClose();
        if (game) {
            if (isCloseRequested) {
                game->requestQuit();
            }
            game->update();
            isRunning = !game->shouldQuit();
            if (game->shouldReturnToMenu()) {
                game.reset();
                menu.refreshSaves();
            }
        } else if (isCloseRequested) {
            isRunning = false;
        } else if (const auto choice = menu.update()) {
            startGame(*choice, game);
        }

        BeginDrawing();
        ClearBackground(kBackgroundColor);
        if (game) {
            game->draw();
        } else {
            menu.draw();
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
