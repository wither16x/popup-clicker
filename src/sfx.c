#include "sfx.h"
#include "background.h"
#include <raylib.h>

static Sound sfx_popup_click;
static Sound sfx_startup_win95;
static Sound sfx_shutdown_win95;
static Sound sfx_error_win95;

void create_sfx()
{
    sfx_popup_click = LoadSound("assets/popup_click.mp3");
    sfx_startup_win95 = LoadSound("assets/startup_win95.mp3");
    sfx_shutdown_win95 = LoadSound("assets/shutdown_win95.mp3");
    sfx_error_win95 = LoadSound("assets/error_win95.mp3");
}

void destroy_sfx()
{
    UnloadSound(sfx_error_win95);
    UnloadSound(sfx_shutdown_win95);
    UnloadSound(sfx_startup_win95);
    UnloadSound(sfx_popup_click);
}

void play_sfx(enum sfx_type sfx)
{
    switch (sfx) {
    case SFXT_POPUP_CLICK: PlaySound(sfx_popup_click); break;
    case SFXT_STARTUP:
        switch (get_background_type()) {
        case BGT_UNKNOWN: break;
        case BGT_WIN95: PlaySound(sfx_startup_win95); break;
        }
        break;
    case SFXT_SHUTDOWN:
        switch (get_background_type()) {
        case BGT_UNKNOWN: break;
        case BGT_WIN95: PlaySound(sfx_shutdown_win95); break;
        }
        break;
    case SFXT_ERROR:
        switch (get_background_type()) {
        case BGT_UNKNOWN: break;
        case BGT_WIN95: PlaySound(sfx_error_win95); break;
        }
        break;
    }
}

void wait_sfx(enum sfx_type sfx)
{
    switch (sfx) {
    case SFXT_POPUP_CLICK: while (IsSoundPlaying(sfx_popup_click)); break;
    case SFXT_STARTUP:
        switch (get_background_type()) {
        case BGT_UNKNOWN: break;
        case BGT_WIN95: while (IsSoundPlaying(sfx_startup_win95)); break;
        }
        break;
    case SFXT_SHUTDOWN:
        switch (get_background_type()) {
        case BGT_UNKNOWN: break;
        case BGT_WIN95: while (IsSoundPlaying(sfx_shutdown_win95)); break;
        }
        break;
    case SFXT_ERROR:
        switch (get_background_type()) {
        case BGT_UNKNOWN: break;
        case BGT_WIN95: while (IsSoundPlaying(sfx_error_win95)); break;
        }
        break;
    }
}