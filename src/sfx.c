#include "sfx.h"
#include <raylib.h>

static Sound sfx_popup_click;

void create_sfx()
{
    sfx_popup_click = LoadSound("assets/popup_click.mp3");
}

void destroy_sfx()
{
    UnloadSound(sfx_popup_click);
}

void play_sfx(enum sfx_type sfx)
{
    switch (sfx) {
    case SFXT_POPUP_CLICK:
        PlaySound(sfx_popup_click);
        break;
    }
}