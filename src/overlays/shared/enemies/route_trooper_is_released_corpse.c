/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

extern s64 route_trooper_is_destroyed(void *object);

/* Returns 1 when the trooper is destroyed (`route_trooper_is_destroyed`) and the byte at 0x458 in its vars
   is clear, else 0. */
u32 route_trooper_is_released_corpse(void *moby)
{
    u32 value;
    u32 result;
    u8 blocked;

    value = (u32)*(u8 **)((u8 *)moby + 0xAC);
    blocked = ((u8 *)value)[0x458];
    result = 0;
    if (blocked == 0) {
        value = route_trooper_is_destroyed(moby) != 0;
        result = value;
    }
    value = result;
    return value;
}
