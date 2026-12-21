#pragma once

#include <raylib.h>

constexpr const char FONT_WIN95[] = "assets/font_win95/W95FA.otf";

Font *get_current_font();

/*
    Unloads the current font and loads the font located
    at PATH.
*/
void set_current_font(const char *path);

/*
    To be called at the end.
*/
void destroy_font();