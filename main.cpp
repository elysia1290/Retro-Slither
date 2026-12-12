
#include "raylib.h"

int main() {
    InitWindow(800, 600, "Retro-Slither");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(Color{15, 15, 35, 255});

        DrawText("Retro-Slither", 280, 250, 40, SKYBLUE);
        DrawText("Raylib is working!", 300, 310, 20, RAYWHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
