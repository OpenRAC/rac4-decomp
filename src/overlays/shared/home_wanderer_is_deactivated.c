#include "common.h"
#include "names/levels.h"

/* Returns 1 when the pvar byte at 0x460 is 0 and the moby is in state 3, else 0. */
s64 home_wanderer_is_deactivated(u8 *moby) {
    u8 *pvars;
    s64 result;

    pvars = *(u8 **)(moby + 0xAC);
    result = 0;
    if (pvars[0x460] == 0) {
        s32 t = (moby[0x20] == 3);
        result = t;
    }
    return result;
}
