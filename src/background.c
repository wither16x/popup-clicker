#include "background.h"
#include "window.h"
#include <math.h>
#include <raylib.h>
#include <stdlib.h>
#include <string.h>

static Texture2D bg_texture;
static char *curr_path;

void init_background()
{
    bg_texture = LoadTexture(BG_WIN95);
    curr_path = malloc(strlen(BG_WIN95) + 1);
    strcpy(curr_path, BG_WIN95);
}

void set_current_background(const char *path)
{
    if (curr_path && strcmp(curr_path, path) != 0) {
        UnloadTexture(bg_texture);
        bg_texture = LoadTexture(path);
        free(curr_path);
        curr_path = malloc(strlen(path) + 1);
        strcpy(curr_path, path);
    }
}

void draw_background()
{
    float scale = fmaxf(
        (float)WINDOW_WIDTH  / bg_texture.width,
        (float)WINDOW_HEIGHT / bg_texture.height
    );

    DrawTextureEx(bg_texture,
        (Vector2){
            (WINDOW_WIDTH  - bg_texture.width  * scale) * 0.5f,
            (WINDOW_HEIGHT - bg_texture.height * scale) * 0.5f
        },
        0.0f,
        scale,
        WHITE
    );
}

void destroy_background()
{
    UnloadTexture(bg_texture);
}