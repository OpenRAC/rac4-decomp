#include "common.h"
#include "names/levels.h"

s32 hud_counter_show();

/* Calls the counter display with its four arguments and a fifth argument of -1. */
s32 hud_counter_show_default(s32 a1, s32 a2, s32 a3, s32 a4) {
    return hud_counter_show(a1, a2, a3, a4, -1);
}
