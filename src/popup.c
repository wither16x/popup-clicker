#include "popup.h"
#include "font.h"
#include "mouse.h"
#include "sfx.h"
#include "threads.h"
#include "window.h"
#include <raylib.h>
#include <stdio.h>
#include <string.h>

int popup_clicks = 0;

static Texture2D popup_texture;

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
    popup_texture = LoadTexture("assets/win95.png");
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
            WINDOW_WIDTH - 20 * ((float)strlen(buf) / 2) - 20,
            0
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