#pragma once

enum sfx_type {
    SFXT_POPUP_CLICK,
};

void create_sfx();
void destroy_sfx();
void play_sfx(enum sfx_type sfx);