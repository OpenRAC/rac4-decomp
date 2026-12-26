#include "common.h"
#include "names/levels.h"

/* Returns 1 when the moby is in mode 2 and state 0x11. */
s64 shield_boss_is_dead(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 0x2) {
        s32 matches = *(u8 *)(moby + 0x20) == 0x11;
        result = matches;
    }
    return result;
}
