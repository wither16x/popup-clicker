#include "sfx.h"
#include "os.h"
#include <raylib.h>

static Sound sfx_popup_click;

static Sound sfx_startup_win95;
static Sound sfx_startup_winxp;
static Sound sfx_startup_win7;
static Sound sfx_startup_win10;
static Sound sfx_startup_win11;

static Sound sfx_shutdown_win95;
static Sound sfx_shutdown_winxp;
static Sound sfx_shutdown_win7;
static Sound sfx_shutdown_win10;
static Sound sfx_shutdown_win11;

static Sound sfx_error_win95;
static Sound sfx_error_winxp;
static Sound sfx_error_win7;
static Sound sfx_error_win10;
static Sound sfx_error_win11;

void create_sfx()
{
    sfx_popup_click = LoadSound("assets/popup_click.mp3");

    sfx_startup_win95 = LoadSound("assets/startup_win95.mp3");
    sfx_startup_winxp = LoadSound("assets/startup_winxp.mp3");
    /* Startup sound for Windows 7 and 10 are the same */
    sfx_startup_win7 = LoadSound("assets/startup_win7.mp3");
    sfx_startup_win10 = LoadSound("assets/startup_win7.mp3");
    sfx_startup_win11 = LoadSound("assets/startup_win11.mp3");

    sfx_shutdown_win95 = LoadSound("assets/shutdown_win95.mp3");
    sfx_shutdown_winxp = LoadSound("assets/shutdown_winxp.mp3");
    sfx_shutdown_win7 = LoadSound("assets/shutdown_win7.mp3");
    sfx_shutdown_win10 = LoadSound("assets/shutdown_win10.mp3");
    sfx_shutdown_win11 = LoadSound("assets/shutdown_win11.mp3");

    sfx_error_win95 = LoadSound("assets/error_win95.mp3");
    sfx_error_winxp = LoadSound("assets/error_winxp.mp3");
    sfx_error_win7 = LoadSound("assets/error_win7.mp3");
    sfx_error_win10 = LoadSound("assets/error_win10.mp3");
    sfx_error_win11 = LoadSound("assets/error_win11.mp3");
}

void destroy_sfx()
{
    UnloadSound(sfx_error_win11);
    UnloadSound(sfx_error_win10);
    UnloadSound(sfx_error_win7);
    UnloadSound(sfx_error_winxp);
    UnloadSound(sfx_error_win95);

    UnloadSound(sfx_shutdown_win11);
    UnloadSound(sfx_shutdown_win10);
    UnloadSound(sfx_shutdown_win7);
    UnloadSound(sfx_shutdown_winxp);
    UnloadSound(sfx_shutdown_win95);

    UnloadSound(sfx_startup_win11);
    UnloadSound(sfx_startup_win10);
    UnloadSound(sfx_startup_win7);
    UnloadSound(sfx_startup_winxp);
    UnloadSound(sfx_startup_win95);

    UnloadSound(sfx_popup_click);
}

void play_sfx(enum sfx_type sfx)
{
    switch (sfx) {
    case SFXT_POPUP_CLICK: PlaySound(sfx_popup_click); break;
    case SFXT_STARTUP:
        switch (get_os_type()) {
        case OS_WIN95: PlaySound(sfx_startup_win95); break;
        case OS_WINXP: PlaySound(sfx_startup_winxp); break;
        case OS_WIN7: PlaySound(sfx_startup_win7); break;
        case OS_WIN10: PlaySound(sfx_startup_win10); break;
        case OS_WIN11: PlaySound(sfx_startup_win11); break;
        }
        break;
    case SFXT_SHUTDOWN:
        switch (get_os_type()) {
        case OS_WIN95: PlaySound(sfx_shutdown_win95); break;
        case OS_WINXP: PlaySound(sfx_shutdown_winxp); break;
        case OS_WIN7: PlaySound(sfx_shutdown_win7); break;
        case OS_WIN10: PlaySound(sfx_shutdown_win10); break;
        case OS_WIN11: PlaySound(sfx_shutdown_win11); break;
        }
        break;
    case SFXT_ERROR:
        switch (get_os_type()) {
        case OS_WIN95: PlaySound(sfx_error_win95); break;
        case OS_WINXP: PlaySound(sfx_error_winxp); break;
        case OS_WIN7: PlaySound(sfx_error_win7); break;
        case OS_WIN10: PlaySound(sfx_error_win10); break;
        case OS_WIN11: PlaySound(sfx_error_win11); break;
        }
        break;
    }
}

void wait_sfx(enum sfx_type sfx)
{
    switch (sfx) {
    case SFXT_POPUP_CLICK: while (IsSoundPlaying(sfx_popup_click)); break;
    case SFXT_STARTUP:
        switch (get_os_type()) {
        case OS_WIN95: while (IsSoundPlaying(sfx_startup_win95)); break;
        case OS_WINXP: while (IsSoundPlaying(sfx_startup_winxp)); break;
        case OS_WIN7: while (IsSoundPlaying(sfx_startup_win7)); break;
        case OS_WIN10: while (IsSoundPlaying(sfx_startup_win10)); break;
        case OS_WIN11: while (IsSoundPlaying(sfx_startup_win11)); break;
        }
        break;
    case SFXT_SHUTDOWN:
        switch (get_os_type()) {
        case OS_WIN95: while (IsSoundPlaying(sfx_shutdown_win95)); break;
        case OS_WINXP: while (IsSoundPlaying(sfx_shutdown_winxp)); break;
        case OS_WIN7: while (IsSoundPlaying(sfx_shutdown_win7)); break;
        case OS_WIN10: while (IsSoundPlaying(sfx_shutdown_win10)); break;
        case OS_WIN11: while (IsSoundPlaying(sfx_shutdown_win11)); break;
        }
        break;
    case SFXT_ERROR:
        switch (get_os_type()) {
        case OS_WIN95: while (IsSoundPlaying(sfx_error_win95)); break;
        case OS_WINXP: while (IsSoundPlaying(sfx_error_winxp)); break;
        case OS_WIN7: while (IsSoundPlaying(sfx_error_win7)); break;
        case OS_WIN10: while (IsSoundPlaying(sfx_error_win10)); break;
        case OS_WIN11: while (IsSoundPlaying(sfx_error_win11)); break;
        }
        break;
    }
}