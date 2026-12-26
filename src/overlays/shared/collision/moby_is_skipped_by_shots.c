#include "common.h"
#include "names/levels.h"

// True for no moby, a moby without flag 0x4000 in +0x34, or one of class 0x1F8C.

typedef struct ShotTargetMoby {
    char _p0[0x34];
    u16 mode_flags;
    char _p36[0xBC - 0x36];
    s16 class_id;
} ShotTargetMoby;

s32 moby_is_skipped_by_shots(ShotTargetMoby *moby) {
    s32 skipped = 0;

    if (moby == 0 || !(moby->mode_flags & 0x4000) || moby->class_id == 0x1F8C) {
        skipped = 1;
    }
    return skipped;
}
