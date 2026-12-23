#include "raylib.h"
#include "ui/Renderer.h"

int main() {
    InitWindow(kWindowWidth, kWindowHeight, kWindowTitle);
    SetTargetFPS(kTargetFps);

    while (!WindowShouldClose()) {
        // TODO (Member 5): update and draw the Menu or the GameScreen.
        BeginDrawing();
        ClearBackground(RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
