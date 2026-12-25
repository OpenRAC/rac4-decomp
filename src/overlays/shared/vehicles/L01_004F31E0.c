#include "common.h"

/* Returns 1 when byte 0x67 of the linked moby at +0xB8 is 0xB and byte 0x40 of the private data
   is set. */
s32 func_L01_004F31E0(const u8 *moby)
{
    const u8 *driver = *(const u8 *const *)(moby + 0xB8);
    const u8 *vars;
    if (driver[0x67] != 0xB)
        return 0;
    vars = *(const u8 *const *)(moby + 0xAC);
    return vars[0x40] != 0;
}
