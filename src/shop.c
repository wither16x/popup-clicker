#include "shop.h"
#include "window.h"
#include <raylib.h>

static Texture2D shop_icon_texture;

void create_shop_icon()
{
    shop_icon_texture = LoadTexture("assets/shop_icon.png");
}

void destroy_shop_icon()
{
    UnloadTexture(shop_icon_texture);
}

void draw_shop_icon()
{
    DrawTexture(shop_icon_texture,
        WINDOW_WIDTH - shop_icon_texture.width * 2,
        shop_icon_texture.height,
        WHITE
    );
}