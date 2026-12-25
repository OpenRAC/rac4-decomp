#include "common.h"
#include "names/pal/levels.h"

typedef struct O {
    char _p0[0x20];
    u8 f20;
    char _p21[0xBC - 0x21];
    s16 fBC;
} O;

extern O *D_0039D230[];
extern s32 D_0039D298[];

/* Returns 1 when D_0039D298[index] is 0, D_0039D230[index] is NULL, its byte 0x20 is 0xFE or 0xFD, or its s16 at 0xBC is neither 0x20AB nor 0x20E3; else 0. */
s32 tracked_moby_slot_is_free(s32 index)
{
    O *moby;

    moby = D_0039D230[index];
    if (D_0039D298[index] == 0) {
        return 1;
    }
    if (moby == NULL || moby->f20 == 0xFE || moby->f20 == 0xFD) {
        return 1;
    }
    if (moby->fBC != 0x20AB && moby->fBC != 0x20E3) {
        return 1;
    }
    return 0;
}
