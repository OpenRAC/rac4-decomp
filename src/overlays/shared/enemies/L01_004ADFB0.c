#include "common.h"

/* Returns 1 when the moby is in mode 5 and state 11, probably the flying enemy's destroyed
   state. */
s64 func_L01_004ADFB0(u8 *moby) {
    s64 destroyed = 0;
    if (moby[0x69] == 5) {
        s32 state_matches = moby[0x20] == 0xB;
        destroyed = state_matches;
    }
    return destroyed;
}
