/* cflags: @divpad */
#include "common.h"

typedef struct {
    s32 handles[4];
    u8 lowest;
} Meter;

typedef struct {
    u8 pad0[0xAC];
    Meter *meter;
} Owner;

extern s32 func_L08_00670E70(s32, s32 *);

f32 func_L08_004B81B8(Owner *owner)
{
    Meter *m = owner->meter;
    f32 best = 0.0f;
    s32 i;

    if (m->lowest) {
        best = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        s32 total;
        s32 cur;
        f32 f;

        if (m->handles[i] == -1) {
            continue;
        }
        cur = func_L08_00670E70(m->handles[i], &total);
        if (total == 0) {
            continue;
        }
        f = 1.0f -
            (f32)cur / (f32)total;
        if (m->lowest != 0 ? f < best : best < f) {
            best = f;
        }
    }
    return best;
}
