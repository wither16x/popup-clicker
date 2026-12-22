/*
    Options for developers:

        --no-startup-sfx        : disable sound effect on startup
        --no-shutdown-sfx       : disable sound effect on shutdown
*/

#include <raylib.h>
#include <stdlib.h>
#include <string.h>
#include "autoclicker.h"
#include "background.h"
#include "font.h"
#include "os.h"
#include "sfx.h"
#include "threads.h"
#include "timer.h"
#include "window.h"
#include "popup.h"
#include "utils.h"

static bool startup = true;
static bool shutdown_sfx = true;

static void update()
{
    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreen();
    }

    switch (get_os_type()) {
    case OS_WIN95:
        set_popup(POPUP_WIN95);
        set_current_font(FONT_WIN95);
        set_current_background(BG_WIN95);
        set_threads_icon(THREADS_WIN95);
        set_autoclicker_icon(AUTOCLICKER_WIN95);
        break;
    case OS_WINXP:
        set_popup(POPUP_WINXP);
        set_current_font(FONT_WINXP);
        set_current_background(BG_WINXP);
        set_threads_icon(THREADS_WINXP);
        set_autoclicker_icon(AUTOCLICKER_WINXP);
        break;
    case OS_WIN7:
        set_popup(POPUP_WIN7);
        set_current_font(FONT_WIN7);
        set_current_background(BG_WIN7);
        set_threads_icon(THREADS_WIN7);
        set_autoclicker_icon(AUTOCLICKER_WIN7);
        break;
    case OS_WIN10:
        set_popup(POPUP_WIN10);
        set_current_font(FONT_WIN7);
        set_current_background(BG_WIN10);
        set_threads_icon(THREADS_WIN10);
        set_autoclicker_icon(AUTOCLICKER_WIN10);
        break;
    case OS_WIN11:
        set_popup(POPUP_WIN11);
        set_current_font(FONT_WIN11);
        set_current_background(BG_WIN11);
        break;
    }

    update_threads();
    update_timer();
    update_autoclicker();
    update_os();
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
        draw_threads_icon();
        draw_autoclicker_icon();
        draw_os_icon();
        draw_popup();
    EndTextureMode();

    BeginDrawing();
        draw(target_texture);
    EndDrawing();
}

int main(int argc, char *argv[])
{
    SetTraceLogLevel(LOG_ERROR);

    if (argc <= 1) {
        goto skip_args;
    }

    for (int arg = 0; arg < argc; arg++) {
        if (strcmp(argv[arg], "--no-startup-sfx") == 0) {
            startup = false;
        }
        if (strcmp(argv[arg], "--no-shutdown-sfx") == 0) {
            shutdown_sfx = false;
        }
        if (strcmp(argv[arg], "--start-clicks") == 0) {
            popup_clicks = atoi(argv[arg + 1]);
        }
    }

skip_args:
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Pop-Up Clicker");
    SetWindowMinSize(WINDOW_WIDTH, WINDOW_HEIGHT);

    InitAudioDevice();
    create_sfx();

    set_os(OS_WIN95);
    init_background();
    init_font();
    create_popup();
    create_threads_icon();
    create_autoclicker_icon();

    RenderTexture2D target_texture = LoadRenderTexture(WINDOW_WIDTH, WINDOW_HEIGHT);
    SetTextureFilter(target_texture.texture, TEXTURE_FILTER_POINT);

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        update();
        render(&target_texture);
    }

    if (shutdown_sfx) {
        play_sfx(SFXT_SHUTDOWN);
        wait_sfx(SFXT_SHUTDOWN);
    }

    destroy_background();
    destroy_threads_icon();
    destroy_autoclicker_icon();
    destroy_os_icon();
    destroy_popup();
    destroy_font();
    UnloadRenderTexture(target_texture);
    destroy_sfx();
    CloseAudioDevice();
    CloseWindow();
}