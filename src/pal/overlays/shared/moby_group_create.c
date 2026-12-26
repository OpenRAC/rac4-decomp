#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct { s16 v[24]; } MobyGroupRecord;
extern MobyGroupRecord moby_group_records[];
extern s32 moby_group_next_slot;
extern s32 moby_group_first_index;
extern u8 *moby_array;
extern s32 moby_group_lists[];

/* Points the first null `moby_group_lists` entry from cursor `moby_group_next_slot` at a `moby_group_records` record for obj; 0xFF if none. */
s32 moby_group_create(u8 *obj) {
    s32 i;
    s32 idx;

    for (i = 0; i < 32; i++) {
        idx = moby_group_first_index + (moby_group_next_slot + i) % 32;
        if (moby_group_lists[idx] == 0) {
            break;
        }
    }
    if (i == 32) {
        return 0xFF;
    }
    i = (moby_group_next_slot + i) % 32;
    moby_group_next_slot = (i + 1) % 32;
    moby_group_lists[idx] = (s32)&moby_group_records[i];
    moby_group_records[i].v[0] = ((obj - moby_array) >> 8) | 0x8000;
    obj[0x21] = idx;
    return idx;
}
