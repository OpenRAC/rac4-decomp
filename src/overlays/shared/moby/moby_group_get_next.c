#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

/* Ported from func_L01_00445D30 in OpenRAC rac3-decomp (src/levels/shared/L01_004453B8.c at d1b8273958, GPL-3), with NTSC-U rac4 symbols. */
extern u8 *group_iterator_moby;
extern s32 moby_group_last_index;
extern s16 *group_iterator;
extern s16 *moby_group_lists[];
extern u8 *moby_array;
extern u16 group_iterator_index;
/* Returns the next member of a moby's group after it that passes the dead or alive filter,
   resuming the walk or finding the moby in its group first. Returns 0 with the moby in `out`, or
   -1. */
s32 moby_group_get_next(u8 **out, u8 *moby, s32 include_dead, s32 dead_only) {
    s16 *p;
    s32 dead;
    s32 idx;
    *out = 0;
    if (moby != group_iterator_moby) {
        if (moby_group_last_index < moby[33]) {
            goto fail;
        }
        group_iterator_moby = 0;
        group_iterator = moby_group_lists[moby[33]];
        if (group_iterator == 0) {
        fail:
            return -1;
        }
        group_iterator = group_iterator - 1;
        do {
            p = group_iterator;
            group_iterator = p + 1;
            idx = p[1] & 0x7FFF;
            group_iterator_index = idx;
            group_iterator_moby = moby_array + (idx << 8);
            if (p[1] < 0) {
                goto fail;
            }
        } while (moby != group_iterator_moby);
    } else if (*group_iterator < 0) {
        goto fail;
    }
    do {
        p = group_iterator;
        group_iterator = p + 1;
        idx = p[1] & 0x7FFF;
        group_iterator_index = idx;
        group_iterator_moby = moby_array + (idx << 8);
        *out = group_iterator_moby;
        dead = (s8)group_iterator_moby[32] < 0;
        if (!include_dead) {
            if (dead_only) {
                continue;
            }
            if (!dead) {
                goto ret0;
            }
        } else if (!dead_only || dead) {
        ret0:
            return 0;
        }
    } while (*group_iterator >= 0);
    *out = 0;
    return -1;
}
