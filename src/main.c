#include <raylib.h>
#include "window.h"

int main()
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Pop-Up Clicker");

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        EndDrawing();
    }

    CloseWindow();
}