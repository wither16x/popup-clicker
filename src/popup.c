#include "popup.h"
#include "window.h"
#include <raylib.h>

int popup_clicks = 0;

static Texture2D popup_texture;

void create_popup()
{
    popup_texture = LoadTexture("assets/win95.png");
}

void draw_popup()
{
    DrawTexture(popup_texture,
        WINDOW_WIDTH / 2 - popup_texture.width / 2,
        WINDOW_HEIGHT / 2 - popup_texture.height / 2,
        WHITE
    );
}

void destroy_popup()
{
    UnloadTexture(popup_texture);
}