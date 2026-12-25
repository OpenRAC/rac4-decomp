#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct O { char _p0[0x20]; u8 f20; char _p21[0xBC - 0x21]; s16 fBC; } O;
extern O *tracked_mobys[];
extern s32 tracked_moby_times[];

// Whether table entry slot can be reused: nothing recorded in it, no object, an object in
// state 0xFE or 0xFD, or an object whose type is neither 0x20AB nor 0x20E3.
s32 tracked_moby_slot_is_free(s32 slot) {
    O *moby = tracked_mobys[slot];
    if (tracked_moby_times[slot] == 0) {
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
