#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005F8E68(u8 *p);

/* Returns 1 when func_L00_005F8E68 returns 1, or moby is null, or its state byte is 4, 0xFD or 0xFE; else 0. */
s32 lesson_target_is_down(u8 *moby) {
    s32 down;
    u8 state;

    down = 0;
    if ((func_L00_005F8E68(moby) == 1) || ((state = moby[0x20]) == 4) || (moby == 0) || (state == 0xFE) || (state == 0xFD)) {
        down = 1;
    }
    return down;
}
