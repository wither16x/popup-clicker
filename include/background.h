#pragma once

constexpr const char BG_WIN95[] = "assets/bg_win95.png";

enum bg_type {
    BGT_UNKNOWN, // should never happen
    BGT_WIN95,
};

void set_background(const char *path);
void draw_background();
enum bg_type get_background_type();

/*
    To be called at the end.
*/
void destroy_background();