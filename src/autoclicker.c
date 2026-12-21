/*
    Autoclicker gives points every second.
*/

#include "autoclicker.h"
#include "font.h"
#include "popup.h"
#include "sfx.h"
#include "window.h"
#include "mouse.h"
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cps = 0;
static int price = 250;
static Texture2D autoclicker_icon_texture;
static char *curr_path;

static bool is_icon_clicked()
{
    float scale = 0.4;
    float icon_x = WINDOW_WIDTH - (autoclicker_icon_texture.width + 20) * scale;
    float icon_y = autoclicker_icon_texture.height * 2 * scale;

    Rectangle texture_area = {
        icon_x,
        icon_y,
        (float)autoclicker_icon_texture.width,
        (float)autoclicker_icon_texture.height
    };

    return CheckCollisionPointRec(get_virtual_mouse_pos(), texture_area)
        && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void create_autoclicker_icon()
{
    autoclicker_icon_texture = LoadTexture(AUTOCLICKER_WIN95);
    curr_path = malloc(strlen(AUTOCLICKER_WIN95) + 1);
    strcpy(curr_path, AUTOCLICKER_WIN95);
}

void destroy_autoclicker_icon()
{
    UnloadTexture(autoclicker_icon_texture);
}

void draw_autoclicker_icon()
{
    float scale = 0.4;
    float icon_x = WINDOW_WIDTH - (autoclicker_icon_texture.width + 20) * scale;
    float icon_y = autoclicker_icon_texture.height * 2 * scale;

    DrawTextureEx(autoclicker_icon_texture,
        (Vector2){
            icon_x,
            icon_y
        },
        0,
        scale,
        WHITE
    );

    char cps_buf[255];
    char cost_buf[255];
    snprintf(cps_buf, sizeof(cps_buf), "CPS: %d", cps);
    snprintf(cost_buf, sizeof(cost_buf), "Cost: %d", price);
    DrawTextEx(*get_current_font(),
        cps_buf,
        (Vector2){
            icon_x,
            icon_y + autoclicker_icon_texture.height * scale
        }, 20, 2.0, WHITE
    );
    DrawTextEx(*get_current_font(),
        cost_buf,
        (Vector2){
            icon_x,
            icon_y + autoclicker_icon_texture.height * scale + 25
        }, 20, 2.0, WHITE
    );
}

void update_autoclicker()
{
    if (is_icon_clicked()) {
        if (popup_clicks >= price) {
            ++cps;
            popup_clicks -= price;
            price += 250;
        } else {
            play_sfx(SFXT_ERROR);
        }
    }
}

void set_autoclicker_icon(const char *path)
{
    if (curr_path && strcmp(curr_path, path) != 0) {
        UnloadTexture(autoclicker_icon_texture);
        autoclicker_icon_texture = LoadTexture(path);
        free(curr_path);
        curr_path = malloc(strlen(path) + 1);
        strcpy(curr_path, path);
    }
}