#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 when the byte at +0x69 is 2 and the moby's state is 0x12. */
s64 dark_cathedral_boss_is_in_death_state(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 2) {
        s32 in_state = *(u8 *)(moby + 0x20) == 18;
        result = in_state;
    }
    return result;
}
