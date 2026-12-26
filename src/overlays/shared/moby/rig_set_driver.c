/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Initializes the linked request only when its request word is clear. */
s32 rig_set_driver(void *moby, s32 driven, s32 driver)
{
    u8 *pvars;

    pvars = *(u8 **)((u8 *)moby + 0xAC);
    if (*(u32 *)(pvars + 0x17C))
        return 0;
    *(u32 *)(pvars + 0x17C) = driven;
    *(u8 *)(pvars + 0x1D5) = 1;
    *(u32 *)(pvars + 0x1D0) = driver;
    *(u8 *)(pvars + 0x1D4) = 0;
    return 1;
}
