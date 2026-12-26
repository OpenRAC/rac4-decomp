#include "common.h"
#include "names/levels.h"

/* Returns 1 when the moby's byte at 0x69 is 10 and its state is 37, else 0. */
s64 hover_drone_is_destroyed(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 0xA) {
        s32 t = *(u8 *)(moby + 0x20) == 0x25;
        result = t;
    }
    return result;
}
