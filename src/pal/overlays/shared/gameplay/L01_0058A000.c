#include "common.h"

s32 func_L01_00589E38(void *arg0);

/* When byte +0x10 of the moby's block at +0x40 is set, sets moby flag 2 and returns 1; else
   returns 0. */
s32 func_L01_0058A000(void *moby) {
    if ((*(u8 *)((s8 *)(func_L01_00589E38(moby)) + (0x10))) != 0) {
        (*(u16 *)((s8 *)(moby) + (0x34))) = (u16) ((*(u16 *)((s8 *)(moby) + (0x34))) | 2);
        return 1;
    }
    return 0;
}
