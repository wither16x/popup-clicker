#include "utils.h"
#include "window.h"
#include <raylib.h>

Vector2 get_virtual_pos(Vector2 pos)
{
    float scale = MIN(
        (float)GetScreenWidth()  / WINDOW_WIDTH,
        (float)GetScreenHeight() / WINDOW_HEIGHT
    );

    float offset_x = (GetScreenWidth()  - WINDOW_WIDTH  * scale) * 0.5f;
    float offset_y = (GetScreenHeight() - WINDOW_HEIGHT * scale) * 0.5f;

    return (Vector2){
        (pos.x - offset_x) / scale,
        (pos.y - offset_y) / scale
    };
}