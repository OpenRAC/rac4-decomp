/* cflags: -fno-schedule-insns */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Sends the platform toward its second height after a timer. Returns 0 once it is there, else 1. */
s32 platform_go_to_second_height(u8 *moby) {
    u8 value0;
    s32 value1;
    u8 *vars;
    f32 target_height;
    f32 height;
    f32 scalar5;
    s32 value6;

    vars = *(u8 **)(moby + 0xAC);
    if (*(u8 *)(vars + 0x106) != 0) {
        return 0;
    }
    value0 = *(u8 *)(moby + 0x20);
    if (value0 == 3) {
        return 1;
    }
    scalar5 = 0.100000001f;
    target_height = *(f32 *)(vars + 0xF8);
    height = *(f32 *)(moby + 0x18);
    if ((scalar5 < __builtin_fabsf((height - target_height))) != 0) {
        value6 = timer_tick_pal((vars + 0x120));
        if (value6 != 0) {
            moby_set_state(moby, 3, -1);
        }
        value1 = 1;
    } else {
        value0 = 1;
        value1 = 0;
        *(u8 *)(vars + 0x106) = value0;
    }
    return value1;
}
