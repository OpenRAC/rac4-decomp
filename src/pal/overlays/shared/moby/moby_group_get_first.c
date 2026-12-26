/* cflags: -fno-cse-follow-jumps */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 moby_array;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[2];
extern u16 *D_00222EE0__pal;
extern u16 group_iterator_index_full;
extern u8 *group_iterator_moby_full;
extern s32 moby_group_get_next(u8 **, u8 *);

/* Starts a walk over a moby group and returns its first member that passes the filter: by
   default only living ones, with include_dead any, with both flags only dead ones. Returns 0
   with the moby in `out`, or -1. */
s32 moby_group_get_first(u8 **out, s32 slot, s32 arg2, s32 arg3) {
    u16 **tbl = moby_group_lists;
    u16 id;
    s32 neg;

    if (slot < 0 || slot > moby_group_last_index) {
        *out = 0;
        return -1;
    }
    *out = 0;
    group_iterator_moby_full = 0;
    D_00222EE0__pal = tbl[slot];
    if (D_00222EE0__pal == 0) {
        return -1;
    }
    id = *D_00222EE0__pal & 0x7FFF;
    group_iterator_index_full = id;
    group_iterator_moby_full = (u8 *)(moby_array + (id << 8));
    *out = group_iterator_moby_full;
    neg = (s8)group_iterator_moby_full[0x20] < 0;
    if (arg2 == 0) {
        if (arg3 == 0 && !neg) {
            return 0;
        }
        return moby_group_get_next(out, group_iterator_moby_full);
    }
    if (arg3 != 0 && !neg) {
        return moby_group_get_next(out, group_iterator_moby_full);
    }
    return 0;
}
