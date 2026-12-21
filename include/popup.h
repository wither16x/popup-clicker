#pragma once

constexpr const char POPUP_WIN95[] = "assets/win95.png";
constexpr const char POPUP_WINXP[] = "assets/winxp.png";

extern int popup_clicks;

void create_popup();
void draw_popup();
void destroy_popup();
void update_popup();
void set_popup(const char *path);