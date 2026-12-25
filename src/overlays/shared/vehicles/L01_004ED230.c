#include "common.h"
/* Returns true when the walker has a driver or gunner and the byte at +0x355 of its data is set. */
s32 func_L01_004ED230(void *moby) {
    u8 *vars=*(u8 **)((u8 *)moby+0xac);
    u8 *vehicle=*(u8 **)(vars+736);
    if (!*(s32 *)(vehicle+0x2b8) && !*(s32 *)(vehicle+0x2bc)) return 0;
    return *(u8 *)(vars+853) != 0;
}
