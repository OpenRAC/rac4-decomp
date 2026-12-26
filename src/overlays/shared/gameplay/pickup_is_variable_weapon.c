#include "common.h"
#include "names/levels.h"

/* Returns 1 when the moby's class is 0x1F1E, the pickup whose weapon id is read from pvar +0xF0. */
s32 pickup_is_variable_weapon(u8 *moby) {
    return *(s16 *)(moby + 0xBC) == 0x1F1E;
}
