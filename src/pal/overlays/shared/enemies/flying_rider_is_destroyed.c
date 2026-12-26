#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 when the byte at +0x69 is 5 and the moby's state is 7. */
s64 flying_rider_is_destroyed(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 5) {
        s32 in_state = *(u8 *)(moby + 0x20) == 7;
        result = in_state;
    }
    return result;
}
