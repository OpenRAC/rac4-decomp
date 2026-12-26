#include "common.h"
#include "names/pal/levels.h"

typedef struct Moby634 Moby634;

typedef struct {
    s16 marker_type;
    s32 f4;
    f32 position_x;
    f32 position_y;
    f32 heading;
    Moby634 *moby;
    s16 f18;
} MobyMarkerSlot;

extern MobyMarkerSlot D_0030E360[];

// Returns the D_0030E360 index whose f14 is moby; else claims the first entry with f0 == -1 (f18 = 0, f14 = moby), or -1.
s32 moby_marker_slot_find_or_claim(Moby634 *moby) {
    s32 i;
    s32 slot = -1;

    for (i = 0; i < 64; i++) {
        if (D_0030E360[i].moby == moby) {
            return i;
        }
        if (slot < 0 && D_0030E360[i].marker_type == -1) {
            slot = i;
        }
    }
    if (slot >= 0) {
        D_0030E360[slot].f18 = 0;
        D_0030E360[slot].moby = moby;
    }
    return slot;
}
