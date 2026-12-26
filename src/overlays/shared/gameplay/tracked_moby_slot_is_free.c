#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct Moby { char _p0[0x20]; u8 state; char _p21[0xBC - 0x21]; s16 class_id; } Moby;
extern Moby *tracked_mobys[];
extern s32 tracked_moby_times[];

// Whether table entry slot can be reused: nothing recorded in it, no object, an object in
// state 0xFE or 0xFD, or an object whose type is neither 0x20AB nor 0x20E3.
s32 tracked_moby_slot_is_free(s32 slot) {
    Moby *moby = tracked_mobys[slot];
    if (tracked_moby_times[slot] == 0) {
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
