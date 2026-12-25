/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/bots/L01_0056EAE8.c, with the US names. */
#include "common.h"

typedef struct {
    s32 f0;
    u8 pad04[0x4C];
} Type1;

extern Type1 D_L01_00248500[128];

/* Return the first free slot in the 128-entry pool. */
Type1 *func_L01_0056BF28(void)
{
    Type1 *slot = D_L01_00248500;
    Type1 *end = slot + 128;

    do {
        if (slot->f0 != 0) {
            ++slot;
        } else {
            return slot;
        }
    } while ((s32)slot < (s32)end);

    return NULL;
}
