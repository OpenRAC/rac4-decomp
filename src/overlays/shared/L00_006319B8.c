#include "common.h"

typedef struct Moby634 Moby634;

typedef struct {
    s16 f0;
    s32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    Moby634 *f14;
    s16 f18;
} Entry634;

extern Entry634 D_0030E260[];

// Returns the D_0030E260 index whose f14 is moby; else claims the first entry with f0 == -1 (f18 = 0, f14 = moby), or -1.
s32 func_L00_006319B8(Moby634 *moby) {
    s32 i;
    s32 slot = -1;

    for (i = 0; i < 64; i++) {
        if (D_0030E260[i].f14 == moby) {
            return i;
        }
        if (slot < 0 && D_0030E260[i].f0 == -1) {
            slot = i;
        }
    }
    if (slot >= 0) {
        D_0030E260[slot].f18 = 0;
        D_0030E260[slot].f14 = moby;
    }
    return slot;
}
