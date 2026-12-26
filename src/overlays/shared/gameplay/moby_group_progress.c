/* cflags: @divpad */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 groups[4];
    u8 use_lowest;
} Meter;

typedef struct {
    u8 pad0[0xAC];
    Meter *meter;
} Owner;

extern s32 moby_group_count_unfinished(s32, s32 *);

/* Returns the finished fraction, from 0 to 1, of the owner's four member groups: the largest
   one, or the smallest when the flag byte is set. Empty or missing groups are skipped. */
f32 moby_group_progress(Owner *owner)
{
    Meter *m = owner->meter;
    f32 progress = 0.0f;
    s32 i;

    if (m->use_lowest) {
        progress = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        s32 total;
        s32 unfinished;
        f32 f;

        if (m->groups[i] == -1) {
            continue;
        }
        unfinished = moby_group_count_unfinished(m->groups[i], &total);
        if (total == 0) {
            continue;
        }
        f = 1.0f -
            (f32)unfinished / (f32)total;
        if (m->use_lowest != 0 ? f < progress : progress < f) {
            progress = f;
        }
    }
    return progress;
}
