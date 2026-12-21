#include <raylib.h>
#include "background.h"
#include "font.h"
#include "sfx.h"
#include "window.h"
#include "popup.h"
#include "utils.h"

static bool startup = true;

static void update()
{
    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreen();
    }

    if (get_background_type() == BGT_WIN95) {
        set_current_font(FONT_WIN95);
    }

    update_popup();
}

static void draw(RenderTexture2D *target_texture)
{
    ClearBackground(BLACK);

    float scale = MIN(
        (float)GetScreenWidth()  / WINDOW_WIDTH,
        (float)GetScreenHeight() / WINDOW_HEIGHT
    );

    DrawTexturePro(
        target_texture->texture,
        (Rectangle){
            0.0f,
            0.0f,
            (float)target_texture->texture.width,
            -(float)target_texture->texture.height
        },
        (Rectangle){
            (GetScreenWidth()  - WINDOW_WIDTH  * scale) * 0.5f,
            (GetScreenHeight() - WINDOW_HEIGHT * scale) * 0.5f,
            WINDOW_WIDTH * scale,
            WINDOW_HEIGHT * scale},
        (Vector2){0, 0}, 0.0f, WHITE);
}

static void render(RenderTexture2D *target_texture)
{
    /*
        When the game starts, the background displays, the sound plays and next
        the interactive elements appear.
    */
    if (startup) {
        BeginTextureMode(*target_texture);
            ClearBackground(BLACK);
            draw_background();
        EndTextureMode();
        BeginDrawing();
            draw(target_texture);
        EndDrawing();
        play_sfx(SFXT_STARTUP);
        wait_sfx(SFXT_STARTUP);
        startup = false;
    }

    BeginTextureMode(*target_texture);
        ClearBackground(BLACK);
        draw_background();
        draw_popup();
    EndTextureMode();

    BeginDrawing();
        draw(target_texture);
    EndDrawing();
}

int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Pop-Up Clicker");
    SetWindowMinSize(WINDOW_WIDTH, WINDOW_HEIGHT);

    InitAudioDevice();
    create_sfx();

    set_background(BG_WIN95);
    create_popup();

    RenderTexture2D target_texture = LoadRenderTexture(WINDOW_WIDTH, WINDOW_HEIGHT);
    SetTextureFilter(target_texture.texture, TEXTURE_FILTER_POINT);

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        update();
        render(&target_texture);
    }

    play_sfx(SFXT_SHUTDOWN);
    wait_sfx(SFXT_SHUTDOWN);

    destroy_background();
    destroy_popup();
    destroy_font();
    UnloadRenderTexture(target_texture);
    destroy_sfx();
    CloseAudioDevice();
    CloseWindow();
}