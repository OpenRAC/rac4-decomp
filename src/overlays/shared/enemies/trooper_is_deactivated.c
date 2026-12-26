#include "common.h"
#include "names/levels.h"

/* Returns 1 when the pvar byte at 0x460 is 0 and the moby is in state 16, else 0. */
s64 trooper_is_deactivated(u8 *moby) {
    s64 result = 0;
    u8 *pvars = *(u8 **)(moby + 0xAC);

    if (pvars[0x460] == 0) {
        s32 t = (moby[0x20] == 0x10);
        result = t;
    }
    return result;
}
