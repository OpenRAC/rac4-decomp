#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 moby_array;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[];
extern s32 moby_switch_is_satisfied(void *);

/* Returns 0 when one object of the u16 id list of slot arg0 in `moby_group_lists` fails moby_switch_is_satisfied, else 1. */
s32 moby_group_switches_are_satisfied(s32 arg0) {
    u16 *ent;
    s32 r;

    if (arg0 == -1) {
        return 1;
    }
    if (arg0 == 0xFF) {
        return 1;
    }
    ent = moby_group_lists[arg0];
    while ((arg0 & 0xFF) != 0xFF && arg0 <= moby_group_last_index && ent != 0) {
        if ((s16)ent[-1] < 0 && ent != moby_group_lists[arg0]) {
            break;
        }
        r = moby_array + ((*ent & 0x7FFF) << 8);
        if (r == 0) {
            break;
        }
        if (!moby_switch_is_satisfied((void *)r)) {
            return 0;
        }
        ent++;
    }
    return 1;
}
