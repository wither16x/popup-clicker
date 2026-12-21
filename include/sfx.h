#pragma once

enum sfx_type {
    SFXT_POPUP_CLICK,
    SFXT_STARTUP,
    SFXT_SHUTDOWN,
    SFXT_ERROR
};

void create_sfx();
void destroy_sfx();
void play_sfx(enum sfx_type sfx);

/*
    Wait for a sound effect to end.
    No-op if the sound effect is not playing.
*/
void wait_sfx(enum sfx_type sfx);