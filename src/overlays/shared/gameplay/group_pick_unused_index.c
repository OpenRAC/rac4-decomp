#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 func_L00_005E60A0(s32);
extern u8 *level_areas;

/* Picks a random index from the moby's linked list that is not yet marked used in the pvar
   bitmask at +0x84, resetting the mask when all are used and avoiding the previous item. */
s32 group_pick_unused_index(u8 *moby) {
    u8 *pvars;
    u8 *group;
    s32 index = 0;
    s32 is_free;
    s32 v1;
    s32 n;
    s32 tries;
    u32 used_mask;

    pvars = *(u8 **)(moby + 0xAC);
    if (*(s32 *)(pvars + 0x58) == -1) {
        goto done;
    }
    group = level_areas + (*(s32 *)(pvars + 0x58) * 0x30 + 0x20);
    if (*(s16 *)(group + 0x12) < 2) {
        return 0;
    }
    index = func_L00_005E60A0(*(s16 *)(group + 0x12));
    used_mask = *(u32 *)(pvars + 0x84);
    if ((used_mask & (1 << index)) == 0) {
        goto done;
    }
    is_free = 0;
    v1 = index + 1;
    n = *(s16 *)(group + 0x12);
    while (v1 < n && !is_free) {
        if ((used_mask & (1 << v1)) == 0) {
            is_free = 1;
            index = v1;
        }
        v1++;
    }
    if (is_free) {
        return index;
    }
    v1 = 0;
    while (v1 < index && !is_free) {
        if ((*(u32 *)(pvars + 0x84) & (1 << v1)) == 0) {
            is_free = 1;
            index = v1;
        }
        v1++;
    }
    if (is_free) {
        return index;
    }
    *(s32 *)(pvars + 0x84) = 0;
    tries = 4;
    while (*(s32 *)(pvars + 0x80) == (*(s32 **)(group + 0x20))[index] && tries > 0) {
        tries--;
        index = func_L00_005E60A0(*(s16 *)(group + 0x12));
    }
done:
    return index;
}
