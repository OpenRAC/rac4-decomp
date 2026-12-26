#include "common.h"
#include "names/levels.h"

/* Returns 1 when the moby is in state 0x13 or 0x14. */
s32 turret_lesson_is_complete(u8 *moby) {
    return (u32)(moby[0x20] - 0x13) < 2;
}
