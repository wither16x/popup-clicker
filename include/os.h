#pragma once

enum os_type {
    OS_WIN95,
    OS_WINXP,
    OS_WIN7,
    OS_WIN10,
    OS_WIN11
};

void set_os(enum os_type os);
void destroy_os_icon();
void draw_os_icon();
void update_os();

enum os_type get_os_type();