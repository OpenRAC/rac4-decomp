/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

extern s64 hover_drone_is_destroyed(void *object);

/* Returns 1 when the pvars byte at +0x458 is 0 and `hover_drone_is_destroyed` holds (mode 10, state 37),
   else 0. */
u32 hover_drone_is_gone(void *moby)
{
    u32 value;
    u32 result;
    u8 disabled;

    value = (u32)*(u8 **)((u8 *)moby + 0xAC);
    disabled = ((u8 *)value)[0x458];
    result = 0;
    if (disabled == 0) {
        value = hover_drone_is_destroyed(moby) != 0;
        result = value;
    }
    value = result;
    return value;
}
