#include "popup.h"
#include "font.h"
#include "mouse.h"
#include "sfx.h"
#include "threads.h"
#include "window.h"
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int popup_clicks = 0;
static Texture2D popup_texture;
static char *curr_path;

static bool is_popup_clicked()
{
    float popup_x = WINDOW_WIDTH / 2. - popup_texture.width / 2.;
    float popup_y = WINDOW_HEIGHT / 2. - popup_texture.height / 2.;

    Rectangle texture_area = {
        popup_x,
        popup_y,
        (float)popup_texture.width,
        (float)popup_texture.height
    };

    return CheckCollisionPointRec(get_virtual_mouse_pos(), texture_area)
        && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void create_popup()
{
    popup_texture = LoadTexture(POPUP_WIN95);
    curr_path = malloc(strlen(POPUP_WIN95) + 1);
    strcpy(curr_path, POPUP_WIN95);
}

void draw_popup()
{
    DrawTexture(popup_texture,
        WINDOW_WIDTH / 2 - popup_texture.width / 2,
        WINDOW_HEIGHT / 2 - popup_texture.height / 2,
        WHITE
    );

    char buf[255];
    snprintf(buf, sizeof(buf), "Score: %d", popup_clicks);
    DrawTextEx(
        *get_current_font(),
        buf,
        (Vector2){
            WINDOW_WIDTH / 2.f - 20 * ((float)strlen(buf) / 2) - 20,
            WINDOW_HEIGHT - 20
        },
        20, 2.0, WHITE
    );
}

void destroy_popup()
{
    UnloadTexture(popup_texture);
}

void update_popup()
{
    if (is_popup_clicked()) {
        play_sfx(SFXT_POPUP_CLICK);
        popup_clicks += thread_count > 0 ? thread_count : 1;
    }
}

void set_popup(const char *path)
{
    if (curr_path && strcmp(curr_path, path) != 0) {
        UnloadTexture(popup_texture);
        popup_texture = LoadTexture(path);
        free(curr_path);
        curr_path = malloc(strlen(path) + 1);
        strcpy(curr_path, path);
    }
}