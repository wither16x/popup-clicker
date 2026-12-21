/*
    Threads increase the amount of points per click.
*/

#include "threads.h"
#include "font.h"
#include "popup.h"
#include "sfx.h"
#include "mouse.h"
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int thread_count = 0;
static int price = 100;
static Texture2D threads_icon_texture;
static char *curr_path;

static bool is_icon_clicked()
{
    float scale = 0.5;
    float icon_x = 0;
    float icon_y = 0;

    Rectangle texture_area = {
        icon_x,
        icon_y,
        (float)threads_icon_texture.width * scale,
        (float)threads_icon_texture.height * scale
    };

    return CheckCollisionPointRec(get_virtual_mouse_pos(), texture_area)
        && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void create_threads_icon()
{
    threads_icon_texture = LoadTexture(THREADS_WIN95);
    curr_path = malloc(strlen(THREADS_WIN95) + 1);
    strcpy(curr_path, THREADS_WIN95);
}

void destroy_threads_icon()
{
    UnloadTexture(threads_icon_texture);
}

void draw_threads_icon()
{
    float scale = 0.5;
    float icon_x = 0;
    float icon_y = 0;

    DrawTextureEx(threads_icon_texture,
        (Vector2){
            icon_x,
            icon_y
        },
        0,
        scale,
        WHITE
    );

    char count_buf[255];
    char cost_buf[255];
    snprintf(count_buf, sizeof(count_buf), "Threads: %d", thread_count);
    snprintf(cost_buf, sizeof(cost_buf), "Cost: %d", price);
    DrawTextEx(*get_current_font(),
        count_buf,
        (Vector2){
            icon_x,
            icon_y + threads_icon_texture.height * scale
        }, 20, 2.0, WHITE
    );
    DrawTextEx(*get_current_font(),
        cost_buf,
        (Vector2){
            icon_x,
            icon_y + threads_icon_texture.height * scale + 25
        }, 20, 2.0, WHITE
    );
}

void update_threads()
{
    if (is_icon_clicked()) {
        if (popup_clicks >= price) {
            thread_count += 2;
            popup_clicks -= price;
            price *= 2;
        } else {
            play_sfx(SFXT_ERROR);
        }
    }
}

void set_threads_icon(const char *path)
{
    if (curr_path && strcmp(curr_path, path) != 0) {
        UnloadTexture(threads_icon_texture);
        threads_icon_texture = LoadTexture(path);
        free(curr_path);
        curr_path = malloc(strlen(path) + 1);
        strcpy(curr_path, path);
    }
}