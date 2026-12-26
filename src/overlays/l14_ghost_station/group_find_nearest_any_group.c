/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_14.h"
#include "names/levels.h"

extern u16 **tie_group_members;
extern s32 tie_group_count;
extern char *level_ties;

static __inline__ f32 distance(vu0_q *point, vu0_q *from) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(*point, *from);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones()), saved));
}

/* Returns the index of the group member nearest to the object within the given group; when that
   finds nothing or the group is -1 it searches every group, and returns -1 if there is none. */
s32 group_find_nearest_any_group(u8 *object, s32 group) {
    s32 best = -1;
    f32 best_distance;
    u16 *entry;
    char *point;
    s32 i;

    if (group != -1) {
        best_distance = 9999.0f;
        entry = tie_group_members[group];
        while (entry != 0 && (((s16 *)entry)[-1] >= 0 || entry == tie_group_members[group])
               && (point = level_ties + (*entry & 0x7FFF) * 64) != 0) {
            f32 d = distance((vu0_q *)(point + 0x30), (vu0_q *)(object + 0x10));
            if (d < best_distance) {
                best_distance = d;
                best = *entry & 0x7FFF;
            }
            entry++;
        }
    }
    if (best == -1) {
        best_distance = 9999.0f;
        for (i = 0; i < tie_group_count; i++) {
            u16 *e = tie_group_members[i];
            char *p;
            while (e != 0 && (((s16 *)e)[-1] >= 0 || e == tie_group_members[i])
                   && (p = level_ties + (*e & 0x7FFF) * 64) != 0) {
                f32 d = distance((vu0_q *)(p + 0x30), (vu0_q *)(object + 0x10));
                if (d < best_distance) {
                    best_distance = d;
                    best = *e & 0x7FFF;
                }
                e++;
            }
        }
    }
    return best;
}
