#include "raylib.h"

int main(void)
{
    const int screenWidth  = 1800;
    const int screenHeight = 1000;

    InitWindow(screenWidth, screenHeight, "raylib - hello window");
    SetTargetFPS(60);

    // Square dimensions and position (centered)
    const int squareSize = 100;
    const int squareX = screenWidth / 2 - squareSize / 2;
    const int squareY = screenHeight / 2 - squareSize / 2;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RED);
        DrawRectangle(squareX, squareY, squareSize, squareSize, DARKBLUE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
