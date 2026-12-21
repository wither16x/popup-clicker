#pragma once

constexpr const char THREADS_WIN95[] = "assets/thread_icon_win95.png";
constexpr const char THREADS_WINXP[] = "assets/thread_icon_winxp.png";
constexpr const char THREADS_WIN7[] = "assets/thread_icon_win7.png";
constexpr const char THREADS_WIN10[] = "assets/thread_icon_win10.png";

void create_threads_icon();
void destroy_threads_icon();
void draw_threads_icon();
void update_threads();
void set_threads_icon(const char *path);

extern int thread_count;