/* C adapted from OpenRAC/rac3-decomp func_L01_00445D30. */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 *group_iterator_moby;
extern s32 D_L01_00222E60;
extern s16 *group_iterator;
extern s16 *D_L01_0028C0E0[];
extern u8 *D_L01_00222E14;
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
        if (D_L01_00222E60 < moby[33]) {
            goto fail;
        }
        group_iterator_moby = 0;
        group_iterator = D_L01_0028C0E0[moby[33]];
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
            group_iterator_moby = D_L01_00222E14 + (idx << 8);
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
        group_iterator_moby = D_L01_00222E14 + (idx << 8);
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
