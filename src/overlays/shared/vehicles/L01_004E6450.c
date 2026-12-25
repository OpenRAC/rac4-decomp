/* cflags: -O2 -G8 -Wuninitialized */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/vehicles/L01_004E8418.c, with the US names. */
#include "common.h"
extern u8 D_003ABA40[];
extern u8 D_003AB970[];

/* Interface query of a vehicle class: id 0 returns a table of 0x48 bytes and id 6 one of 0xD0
   bytes, storing the size in the output; other ids return null. */
u8 *func_L01_004E6450(s32 arg0, s32 interface_id, s32 *size_out) {
    if (interface_id == 0) goto block_3;
    if (interface_id == 6) goto block_4;
    return NULL;
block_3:
    *size_out = 0x48;
    return D_003ABA40;
block_4:
    *size_out = 0xD0;
    return D_003AB970;
}
