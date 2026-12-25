/* cflags: @ee29 -O2 -G0 */
#include "common.h"
/* Returns whether the hoverbike is in mode 11 after hitting a hazard surface. */
s32 func_L02_004C59E8(void *moby)
{
    if (*(u8 *)((u8 *)moby + 103) == 11) {
        return *(u8 *)((u8 *)*(void **)((u8 *)moby + 172) + 514) != 0;
    }
    return 0;
}
