#include "common.h"
#include "names/levels.h"

/* Returns 1 when the moby is in mode 1 and state 1. */
s64 mission_station_is_active(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 0x1) {
        s32 matches = *(u8 *)(moby + 0x20) == 0x1;
        result = matches;
    }
    return result;
}
