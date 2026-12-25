#include "raylib.h"

int main(void) {
    InitWindow(800, 600, "Snake");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Snake works!", 260, 280, 40, GREEN);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}