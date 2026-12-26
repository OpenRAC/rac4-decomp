/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/extra_view_add_moby.c, with the US names. */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x20];
    s32 mobys[8];
    u8 flags[8];
} ExtraViewList;

extern ExtraViewList D_L01_003B67C0;

/* Store a value in the first free slot and return its index. */
s32 extra_view_add_moby(s32 value, s32 flag)
{
    s32 i = 0;

    flag ^= 1;
    do {
        if (D_L01_003B67C0.mobys[i] != 0) {
            ++i;
        } else {
            D_L01_003B67C0.mobys[i] = value;
            D_L01_003B67C0.flags[i] = flag;
            return i;
        }
    } while (i < 8);
    return -1;
}
