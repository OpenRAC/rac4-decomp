#include "common.h"

extern void *func_004765F0(void *);

/* Stores value in the word at +0x58 of the moby's pvar header block; returns 0 if the moby has
   none. */
s32 func_L01_005B4EB0(void *moby, s32 value)
{
    u8 *block = func_004765F0(moby);
    if (!block)
        return 0;
    *(s32 *)(block + 0x58) = value;
    return 1;
}
