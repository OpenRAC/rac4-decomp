/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

extern s64 drone_is_destroyed(void *object);

/* Returns 1 when the byte at pvars +0x408 is clear and the drone is in the destroyed state. */
u32 func_L01_004C7C58(void *moby)
{
    u32 value;
    u32 result;
    u8 disabled;

    value = (u32)*(u8 **)((u8 *)moby + 0xAC);
    disabled = ((u8 *)value)[0x408];
    result = 0;
    if (disabled == 0) {
        value = drone_is_destroyed(moby) != 0;
        result = value;
    }
    value = result;
    return value;
}
