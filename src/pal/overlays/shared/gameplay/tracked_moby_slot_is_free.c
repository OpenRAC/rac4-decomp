#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby {
    char _p0[0x20];
    u8 state;
    char _p21[0xBC - 0x21];
    s16 class_id;
} Moby;

extern Moby *D_0039D230[];
extern s32 tracked_moby_times[];

/* Returns 1 when `tracked_moby_times`[index] is 0, D_0039D230[index] is NULL, its byte 0x20 is 0xFE or 0xFD, or its s16 at 0xBC is neither 0x20AB nor 0x20E3; else 0. */
s32 tracked_moby_slot_is_free(s32 index)
{
    Moby *moby;

    moby = D_0039D230[index];
    if (tracked_moby_times[index] == 0) {
        return 1;
    }
    if (moby == NULL || moby->state == 0xFE || moby->state == 0xFD) {
        return 1;
    }
    if (moby->class_id != 0x20AB && moby->class_id != 0x20E3) {
        return 1;
    }
    return 0;
}
