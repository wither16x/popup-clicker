#pragma once

constexpr const char BG_WIN95[] = "assets/bg_win95.png";
constexpr const char BG_WINXP[] = "assets/bg_winxp.png";
constexpr const char BG_WIN7[] = "assets/bg_win7.png";
constexpr const char BG_WIN10[] = "assets/bg_win10.png";

void init_background();
void set_current_background(const char *path);
void draw_background();

/*
    To be called at the end.
*/
void destroy_background();