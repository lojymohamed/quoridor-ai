#include <optional>

#include "raylib.h"
#include "ui/GameScreen.h"
#include "ui/Menu.h"
#include "ui/Renderer.h"

int main() {
    InitWindow(kWindowWidth, kWindowHeight, kWindowTitle);
    SetTargetFPS(kTargetFps);

    Menu menu;
    std::optional<GameScreen> game;  // Empty while the menu is open.

    while (!WindowShouldClose()) {
        if (game) {
            game->update();
            if (game->shouldReturnToMenu()) {
                game.reset();
            }
        } else if (const auto settings = menu.update()) {
            game.emplace(*settings);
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
