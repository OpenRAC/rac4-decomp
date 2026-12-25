#include "common.h"
/* Sets bit 2 of the object's flags at +0x34 and returns 1. */
s32 func_L05_00492D88(void *moby) {
    (*(u16 *)((u8 *)(moby) + 0x34)) = (u16) ((*(u16 *)((u8 *)(moby) + 0x34)) | 2);
    return 1;
}
