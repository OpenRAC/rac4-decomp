/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/moby/L01_005A5040.c, with the US names. */
#include "common.h"

typedef struct {
    s32 f0;
    u8 pad04[4];
    s32 f8;
    u8 pad0C[0x10];
} Type1;

extern Type1 D_L01_003B6F78[];

/* Clear the pool slot when its owner matches the supplied key. */
s32 func_L01_005A0CC0(s32 index, s32 key)
{
    Type1 *slot = &D_L01_003B6F78[index];

    if (slot->f0 == key) {
        slot->f8 = 0;
        slot->f0 = 0;
        return 1;
    }
    return 0;
}
