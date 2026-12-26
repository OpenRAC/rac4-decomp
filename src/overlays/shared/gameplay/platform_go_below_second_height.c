/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"

#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 timer_tick(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Sends the platform toward a point 3 units under its second height after a timer. Returns 0
   once it is there, else 1. */
s32 platform_go_below_second_height(u8 *moby) {
    u8 value0;
    s32 value1;
    u8 *vars;
    f32 target_height;
    f32 height;
    f32 scalar5;
    f32 scalar6;
    s32 value7;

    vars = *(u8 **)(moby + 0xAC);
    if (*(u8 *)(vars + 0x106) != 0) {
        return 0;
    }
    value0 = *(u8 *)(moby + 0x20);
    if (value0 == 4) {
        return 1;
    }
    target_height = *(f32 *)(vars + 0xF8);
    height = *(f32 *)(moby + 0x18);
    scalar5 = 3.0f;
    scalar6 = 0.100000001f;
    if ((scalar6 < __builtin_fabsf((height - (target_height - scalar5)))) != 0) {
        value7 = timer_tick((vars + 0x120));
        if (value7 != 0) {
            moby_set_state(moby, 4, -1);
        }
        value1 = 1;
    } else {
        value0 = 1;
        value1 = 0;
        *(u8 *)(vars + 0x106) = value0;
    }
    return value1;
}
