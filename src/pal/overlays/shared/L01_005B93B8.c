#include "common.h"
#include "names/pal/game.h"

extern void *moby_get_motion_vars_pal(void *);

/* Stores value in the word at +0x58 of the moby's pvar header block; returns 0 if the moby has
   none. */
s32 func_L01_005B93B8(void *moby, s32 value)
{
    u8 *block = moby_get_motion_vars_pal(moby);
    if (!block)
        return 0;
    *(s32 *)(block + 0x58) = value;
    return 1;
}