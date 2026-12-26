#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 when the moby is in state 0x15 with 8 at +0x69, the pair set when a bot is taken out
   of play. */
s64 combat_bot_is_down(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 8) {
        s32 down = *(u8 *)(moby + 0x20) == 21;
        result = down;
    }
    return result;
}
