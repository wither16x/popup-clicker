#include <raylib.h>
#include "background.h"
#include "window.h"
#include "popup.h"
#include "utils.h"

static void update()
{
    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreen();
    }

    update_popup();
}

int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Pop-Up Clicker");
    SetWindowMinSize(800, 600);

    create_background();
    create_popup();

    RenderTexture2D target_texture = LoadRenderTexture(WINDOW_WIDTH, WINDOW_HEIGHT);
    SetTextureFilter(target_texture.texture, TEXTURE_FILTER_POINT);

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        update();

        BeginTextureMode(target_texture);
            ClearBackground(BLACK);
            draw_background();
            draw_popup();
        EndTextureMode();

        BeginDrawing();
            ClearBackground(BLACK);

            float scale = MIN(
                (float)GetScreenWidth()  / WINDOW_WIDTH,
                (float)GetScreenHeight() / WINDOW_HEIGHT
            );

            DrawTexturePro(
                target_texture.texture,
                (Rectangle){
                    0.0f,
                    0.0f,
                    (float)target_texture.texture.width,
                    -(float)target_texture.texture.height
                },
                (Rectangle){
                    (GetScreenWidth()  - WINDOW_WIDTH  * scale) * 0.5f,
                    (GetScreenHeight() - WINDOW_HEIGHT * scale) * 0.5f,
                    WINDOW_WIDTH * scale,
                    WINDOW_HEIGHT * scale},
                (Vector2){0, 0}, 0.0f, WHITE);
        EndDrawing();
    }

    destroy_popup();
    destroy_background();
    UnloadRenderTexture(target_texture);
    CloseWindow();
}