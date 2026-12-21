#include "os.h"
#include "font.h"
#include "popup.h"
#include "sfx.h"
#include "window.h"
#include "mouse.h"
#include <raylib.h>
#include <stdio.h>

static int price = 2000;
static Texture2D os_icon_texture;
static enum os_type curr_os_type = OS_WIN95;

static bool is_icon_clicked()
{
    float scale = 0.5;
    float icon_x = os_icon_texture.width * 2 * scale;
    float icon_y = WINDOW_HEIGHT - os_icon_texture.height * 4 * scale;

    Rectangle texture_area = {
        icon_x,
        icon_y,
        (float)os_icon_texture.width,
        (float)os_icon_texture.height
    };

    return CheckCollisionPointRec(get_virtual_mouse_pos(), texture_area)
        && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void set_os(enum os_type os)
{
    switch (os) {
    case OS_WIN95:
        destroy_os_icon();
        os_icon_texture = LoadTexture("assets/icon_winxp.png");
        break;
    case OS_WINXP:
        destroy_os_icon();
        os_icon_texture = LoadTexture("assets/icon_win7.png");
        break;
    case OS_WIN7:
        destroy_os_icon();
        os_icon_texture = LoadTexture("assets/icon_win10.png");
        break;
    case OS_WIN10:
        destroy_os_icon();
        os_icon_texture = LoadTexture("assets/icon_win11.png");
        break;
    case OS_WIN11:
        destroy_os_icon();
        break;
    }
}

void destroy_os_icon()
{
    UnloadTexture(os_icon_texture);
}

void draw_os_icon()
{
    if (curr_os_type == OS_WIN11) {
        return;
    }

    float scale = 0.5;
    float icon_x = os_icon_texture.width * 2 * scale;
    float icon_y = WINDOW_HEIGHT - os_icon_texture.height * 4 * scale;

    DrawTextureEx(os_icon_texture,
        (Vector2){
            icon_x,
            icon_y
        },
        0,
        scale,
        WHITE
    );

    char cost_buf[255];
    snprintf(cost_buf, sizeof(cost_buf), "Cost: %d", price);
    DrawTextEx(*get_current_font(),
        cost_buf,
        (Vector2){
            icon_x / 2,
            icon_y + os_icon_texture.height * scale
        }, 10, 2.0, WHITE
    );
}

void update_os()
{
    if (is_icon_clicked()) {
        if (popup_clicks >= price) {
            popup_clicks -= price;
            price *= 2;

            switch (curr_os_type) {
            case OS_WIN95: curr_os_type = OS_WINXP; break;
            case OS_WINXP: curr_os_type = OS_WIN7; break;
            case OS_WIN7: curr_os_type = OS_WIN10; break;
            case OS_WIN10: curr_os_type = OS_WIN11; break;
            case OS_WIN11: break;
            }

            set_os(curr_os_type);

            play_sfx(SFXT_STARTUP);
        } else {
            play_sfx(SFXT_ERROR);
        }
    }
}

enum os_type get_os_type()
{
    return curr_os_type;
}