#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 moby_array;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[];

/* Counts the entries of the u16 id list of slot arg0 in `moby_group_lists` up to its end mark or a null object. */
s32 moby_group_count_list_entries(s32 arg0) {
    u16 *ent;
    s32 count;
    s32 r;

    ent = moby_group_lists[arg0];
    count = 0;
    while ((arg0 & 0xFF) != 0xFF && arg0 <= moby_group_last_index && ent != 0) {
        if ((s16)ent[-1] < 0 && ent != moby_group_lists[arg0]) {
            break;
        }
        r = moby_array + ((*ent & 0x7FFF) << 8);
        if (r == 0) {
            break;
        }
        count++;
        ent++;
    }
    return count;
}
