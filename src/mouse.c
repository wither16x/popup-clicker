#include "mouse.h"
#include "utils.h"
#include <raylib.h>

Vector2 get_virtual_mouse_pos()
{
    return get_virtual_pos(GetMousePosition());
}