#pragma once

constexpr const char AUTOCLICKER_WIN95[] = "assets/autoclicker_icon_win95.png";
constexpr const char AUTOCLICKER_WINXP[] = "assets/autoclicker_icon_winxp.png";
constexpr const char AUTOCLICKER_WIN7[] = "assets/autoclicker_icon_win7.png";
constexpr const char AUTOCLICKER_WIN10[] = "assets/autoclicker_icon_win10.png";

void create_autoclicker_icon();
void destroy_autoclicker_icon();
void draw_autoclicker_icon();
void update_autoclicker();
void set_autoclicker_icon(const char *path);

extern int cps;