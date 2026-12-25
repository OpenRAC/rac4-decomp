/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"

extern u8 D_00380048[];

/* When selector is 0, stores 24 in size and returns the address of a data block; otherwise
   returns 0. */
s32 func_L41_003E2C48(s32 unused, s32 selector, u32 *size)
{
    if (selector)
        return 0;
    *size = 24;
    return (u32)D_00380048;
}
