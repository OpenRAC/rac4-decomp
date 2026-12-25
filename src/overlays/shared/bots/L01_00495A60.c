/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

extern s64 func_L01_004958F0(void *object);

/* Returns 1 when the bot is down and the pvars byte at +0x458 is clear, else 0. */
u32 func_L01_00495A60(void *moby)
{
    u32 value;
    u32 result;
    u8 disabled;

    value = (u32)*(u8 **)((u8 *)moby + 0xAC);
    disabled = ((u8 *)value)[0x458];
    result = 0;
    if (disabled == 0) {
        value = func_L01_004958F0(moby) != 0;
        result = value;
    }
    value = result;
    return value;
}
