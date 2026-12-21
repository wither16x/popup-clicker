#pragma once

#include <raylib.h>

constexpr const char FONT_WIN95[] = "assets/font_win95/W95FA-Bold.otf";
constexpr const char FONT_WINXP[] = "assets/tahoma.ttf";
constexpr const char FONT_WIN7[] = "assets/font_win7/Segoe UI Bold.ttf";
constexpr const char FONT_WIN11[] = "assets/SegoeUIVF.ttf";

Font *get_current_font();

void init_font();

/*
    Unloads the current font and loads the font located
    at PATH.
*/
void set_current_font(const char *path);

/*
    To be called at the end.
*/
void destroy_font();