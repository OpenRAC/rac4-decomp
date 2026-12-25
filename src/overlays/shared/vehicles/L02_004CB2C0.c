/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"

/* Returns true when the vehicle in the moby's pvars has a driver and the byte at +0x211 of the
   pvars is set. */
s32 func_L02_004CB2C0(void *moby) {
    void *pvars;
    pvars = *(void **)((u8 *)moby + 0xAC);
    if (*(s32 *)((u8 *)*(void **)((u8 *)pvars + 0x170) + 0x2B8) != 0) {
        return *(u8 *)((u8 *)pvars + 0x211) != 0;
    }
    return 0;
}
