#include "common.h"
/* Returns true when the vehicle held in the moby's private data has someone in either of its two
   seats and the byte at +0x335 is set. */
s32 func_L04_0049F418(void *moby) {
    u8 *vars=*(u8 **)((u8 *)moby+0xac);
    u8 *vehicle=*(u8 **)(vars+720);
    if (!*(s32 *)(vehicle+0x2b8) && !*(s32 *)(vehicle+0x2bc)) return 0;
    return *(u8 *)(vars+821) != 0;
}
