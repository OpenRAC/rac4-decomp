#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    f32 f00[8];
    f32 f20[8];
    u8 pad40[0x20];
    f32 f60[8];
    u16 f80[8];
    u8 f90;
    u8 count;
} CompactEntries;

extern s32 cell_list_remove(CompactEntries *entries, s32 index);

/* Removes every entry within 3 units (x, y) of the point; returns 0 without removing anything when
 * one of them is above z. */
s32 func_L01_0056BF38(CompactEntries *entries, f32 x, f32 y, f32 z)
{
    s32 mask = 0;
    s32 i;
    f32 dx;
    f32 dy;

    if (entries->count == 0)
        return 1;
    for (i = 0; i < entries->count; i++) {
        dx = x - entries->f00[i];
        dy = y - entries->f20[i];
        if (dx * dx + dy * dy < 9.0f) {
            if (z < entries->f60[i])
                return 0;
            mask |= 1 << i;
        }
    }
    for (i = entries->count - 1; i >= 0; i--) {
        if ((mask >> i) & 1)
            cell_list_remove(entries, i);
    }
    return 1;
}
