#include "background.h"
#include "window.h"
#include <math.h>
#include <raylib.h>

static Texture2D bg_texture;

void create_background()
{
    bg_texture = LoadTexture("assets/bg_win95.png");
}

void draw_background()
{
    float scale = fminf(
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