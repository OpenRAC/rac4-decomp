#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

f32 moby_get_switch_value(void *);
extern u8 *moby_array;
extern s32 moby_group_last_index;
extern s16 *moby_group_lists[];

// Count the entries of list idx whose object value reaches thresh, those below it, and all of them.
void moby_group_count_by_switch_value(s32 idx, s32 *above, s32 *below, s32 *total, f32 thresh) {
    s16 *p;
    s32 na = 0;
    s32 nb = 0;
    s32 nt = 0;
    u8 *obj;

    p = moby_group_lists[idx];
    if ((u8)idx != 0xFF && moby_group_last_index >= idx && p != 0) {
        do {
            obj = moby_array + ((*p & 0x7FFF) << 8);
            if (obj == 0) break;
            nt++;
            if (thresh <= moby_get_switch_value(obj)) na++;
            else nb++;
            p++;
            if ((u8)idx == 0xFF || moby_group_last_index < idx || p == 0) break;
        } while (p[-1] >= 0 || p == moby_group_lists[idx]);
    }
    if (above != 0) *above = na;
    if (below != 0) *below = nb;
    if (total != 0) *total = nt;
}
