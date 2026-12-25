#include "common.h"

/* Returns 1 when the moby is in state 0x15 with 8 at +0x69, the pair set when a bot is taken out
   of play. */
s64 func_L01_004958F0(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 8) {
        s32 down = *(u8 *)(moby + 0x20) == 0x15;
        result = down;
    }
    return result;
}
