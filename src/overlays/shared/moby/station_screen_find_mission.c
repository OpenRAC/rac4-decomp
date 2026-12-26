/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 *mission_get_record(s32);

/* Returns the first of 64 entries whose value, read through `mission_get_record`, equals the
   argument, or -1. */
s32 station_screen_find_mission(s32 value) {
    s32 i;

    i = 0;
loop_1:
    if (*mission_get_record(i) != value) {
        i += 1;
        if (i >= 0x40) {
            return -1;
        }
        goto loop_1;
    }
    return i;
}
