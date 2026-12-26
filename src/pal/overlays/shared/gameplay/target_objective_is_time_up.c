#include "vu0.h"
#include "names/pal/levels.h"

/* Returns true when the objective has a time limit and its timer has run out. */
s64 target_objective_is_time_up(u8 *moby) {
    s64 value0;
    u8 *ptr1;
    s32 value2;
    s32 value3;
    s32 value4;

    ptr1 = *(u8 **)(moby + 0xAC);
    value2 = *(s32 *)(ptr1 + 0x6C);
    value0 = 0;
    if (value2 > 0) {
        value3 = *(s32 *)(ptr1 + 0x70);
        value4 = (value3 < 1);
        value0 = value4;
    }
    return value0;
}
