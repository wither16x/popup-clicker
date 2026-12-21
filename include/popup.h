#pragma once

constexpr const char POPUP_WIN95[] = "assets/win95.png";
constexpr const char POPUP_WINXP[] = "assets/winxp.png";
constexpr const char POPUP_WIN7[] = "assets/win7.png";
constexpr const char POPUP_WIN10[] = "assets/win10.png";
constexpr const char POPUP_WIN11[] = "assets/win11.png";

extern int popup_clicks;

void create_popup();
void draw_popup();
void destroy_popup();
void update_popup();
void set_popup(const char *path);