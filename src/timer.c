#include "timer.h"
#include "autoclicker.h"
#include "popup.h"
#include <raylib.h>

float timer = 0.0f;
int timer_ticks = 0;

void update_timer()
{
    timer += GetFrameTime();

    if (timer >= 1.0f) {
        timer -= 1.0f;
        ++timer_ticks;

        popup_clicks += cps;
    }
}