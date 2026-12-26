/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/L01_005DCBD0.c, with the US names. */
#include "common.h"

typedef struct {
    u8 pad00[8];
    s32 flags;
    u8 pad0C[0x54 - 0xC];
} DialogueGroup;

extern DialogueGroup D_0031B2F8[];

/* Read the flags of one of the four records. */
s32 func_L01_005D8120(u32 index)
{
    switch (index) {
        case 0:
        case 1:
        case 2:
        case 3:
            return D_0031B2F8[index].flags;
        default:
            return 0;
    }
}
