#include "common.h"
#include "names/pal/levels.h"

/* Returns whether the moby's type byte at +0x69 is 2 and it is in state 0x18. */
s64 cannon_boss_is_destroyed(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 2) {
        s32 t = *(u8 *)(moby + 0x20) == 24;
        result = t;
    }
    return result;
}
