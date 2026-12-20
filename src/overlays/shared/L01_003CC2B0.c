/* cflags: -O2 -G8 -Wuninitialized */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l01_dreadzone_station/L01_003CC598.c, with the US names. */
#include "common.h"
extern void *D_0021EBD0;
s32 func_L01_003CC2B0(s32 arg0) {
    s32 temp_3 = *(s32 *)((u8 *)D_0021EBD0 + 0xAC);
    s32 temp_4;
    if (arg0 < 0) goto block_6;
    if (arg0 < 8) goto block_3;
    temp_4 = arg0 - 8;
    goto block_5;
block_3:
    return temp_3 + (arg0 << 5);
block_5:
    if (temp_4 < 0x38) goto block_7;
block_6:
    return 0;
block_7:
    return temp_3 + 0x100 + (temp_4 << 5);
}
