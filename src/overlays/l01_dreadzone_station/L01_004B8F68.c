/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

extern s64 func_L01_004B8360(void *object);

/* Returns 1 when the pvars byte at +0x458 is 0 and func_L01_004B8360 holds (mode 10, state 37),
   else 0. */
u32 func_L01_004B8F68(void *moby)
{
    u32 value;
    u32 result;
    u8 disabled;

    value = (u32)*(u8 **)((u8 *)moby + 0xAC);
    disabled = ((u8 *)value)[0x458];
    result = 0;
    if (disabled == 0) {
        value = func_L01_004B8360(moby) != 0;
        result = value;
    }
    value = result;
    return value;
}
