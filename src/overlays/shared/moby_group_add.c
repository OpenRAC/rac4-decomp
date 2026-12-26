/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/moby_group_add.c, with the US names. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef s32 (*Fn438488)(s32, s32, void *);
typedef struct { s16 v[24]; } MobyGroupRecord;
extern MobyGroupRecord moby_group_records[];
extern s32 moby_group_first_index;
extern u8 *moby_array;
extern s32 moby_group_lists[];

/* PAL: from rac3-decomp's func_L01_0043B750 */
s32 moby_group_add(s32 idx, u8 *obj) {
    MobyGroupRecord **slot;
    MobyGroupRecord *e;
    MobyGroupRecord *n;
    s32 i;
    slot = (MobyGroupRecord **)((u8 *)((MobyGroupRecord * *)&moby_group_lists) + idx * 4);
    if (*slot == 0) {
        n = (MobyGroupRecord *)((u8 *)moby_group_records + (idx - moby_group_first_index) * 48);
        *slot = n;
        n->v[0] = ((obj - moby_array) >> 8) | 0x8000;
        obj[33] = idx;
        return 1;
    }
    e = (MobyGroupRecord *)((u8 *)moby_group_records + (idx - moby_group_first_index) * 48);
    for (i = 0; i < 23; i++) {
        if (e->v[i] & 0x8000) {
            e->v[i] &= 0x7FFF;
            i++;
            *(s16 *)((u8 *)e + i * 2) = ((obj - moby_array) >> 8) | 0x8000;
            obj[33] = idx;
            return 1;
        }
    }
    return 0;
}
