#include "common.h"

/* Returns 1 when the moby is in mode 9 and state 26, probably the trooper's destroyed state. */
s64 func_L01_004B3D18(u8 *moby) {
    s64 destroyed = 0;
    if (*(u8 *)(moby + 0x69) == 0x9) {
        s32 state_matches = *(u8 *)(moby + 0x20) == 0x1A;
        destroyed = state_matches;
    }
    return destroyed;
}
