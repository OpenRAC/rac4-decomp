/* cflags: @ee29 -O2 -G8 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/gameplay/L01_00492018.c, with the US names. */
#include "pal/object_data.h"

extern PalObject *D_L01_00221BE8;

/* Returns the goal count of the current objective, or -1 when there is none. */
s32 func_L01_004908D8(void) {
    if (D_L01_00221BE8 != NULL) {
        return (s32)D_L01_00221BE8->data[0x6C / sizeof(u32)];
    }
    return -1;
}
