#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct O { char _p0[0x20]; u8 f20; char _p21[0xBC - 0x21]; s16 fBC; } O;
extern O *tracked_mobys[];
/* Returns 1 when the slot has no live moby or its moby is not of class 0x20AB. */
s32 tracked_moby_slot_lacks_20ab(s32 slot) {
    O *moby = tracked_mobys[slot];
    if (moby == NULL || moby->f20 == 0xFE || moby->f20 == 0xFD) {
        return 1;
    }
    return moby->fBC != 0x20AB;
}
