#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct Moby { char _p0[0x20]; u8 state; char _p21[0xBC - 0x21]; s16 class_id; } Moby;
extern Moby *tracked_mobys[];
/* Returns 1 when the slot has no live moby or its moby is not of class 0x20AB. */
s32 tracked_moby_slot_lacks_20ab(s32 slot) {
    Moby *moby = tracked_mobys[slot];
    if (moby == NULL || moby->state == 0xFE || moby->state == 0xFD) {
        return 1;
    }
    return moby->class_id != 0x20AB;
}
