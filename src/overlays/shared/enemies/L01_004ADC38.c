/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

extern s64 func_L01_004ADFB0(void *object);

/* Returns 1 when the moby is destroyed (func_L01_004ADFB0) and the byte at 0x408 in its vars is
   clear, else 0. */
u32 func_L01_004ADC38(void *moby)
{
    u32 value;
    u32 result;
    u8 blocked;

    value = (u32)*(u8 **)((u8 *)moby + 0xAC);
    blocked = ((u8 *)value)[0x408];
    result = 0;
    if (blocked == 0) {
        value = func_L01_004ADFB0(moby) != 0;
        result = value;
    }
    value = result;
    return value;
}
