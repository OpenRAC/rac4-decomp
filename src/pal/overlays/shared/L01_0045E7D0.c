/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

extern s64 bot_is_dead(void *object);

/* Returns 1 when the pvar byte at +0x458 is zero and the moby is in state 0x1B with byte +0x69
   equal to 7. */
u32 func_L01_0045E7D0(void *moby)
{
    u32 value;
    u32 result;
    u8 disabled;

    value = (u32)*(u8 **)((u8 *)moby + 0xAC);
    disabled = ((u8 *)value)[0x458];
    result = 0;
    if (disabled == 0) {
        value = bot_is_dead(moby) != 0;
        result = value;
    }
    value = result;
    return value;
}
