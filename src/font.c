#include "font.h"
#include <raylib.h>

static Font current_font;

Font *get_current_font()
{
    return &current_font;
}

void set_current_font(const char *path)
{
    UnloadFont(current_font);
    current_font = LoadFont(path);
}

void destroy_font()
{
    UnloadFont(current_font);
}