#include "common.h"
#include "names/levels.h"

/* Returns 1 when the moby is in mode 5 and state 0x1A. */
s64 station_boss_is_dead(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 0x5) {
        s32 matches = *(u8 *)(moby + 0x20) == 0x1A;
        result = matches;
    }
    return result;
}
