#include "background.h"
#include "window.h"
#include <math.h>
#include <raylib.h>
#include <string.h>

static Texture2D bg_texture;
static enum bg_type curr_bg_type;

void set_background(const char *path)
{
    UnloadTexture(bg_texture);
    bg_texture = LoadTexture(path);

    if (strcmp(path, BG_WIN95) == 0) {
        curr_bg_type = BGT_WIN95;
    } else {
        curr_bg_type = BGT_UNKNOWN;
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

enum bg_type get_background_type()
{
    return curr_bg_type;
}

void destroy_background()
{
    UnloadTexture(bg_texture);
}