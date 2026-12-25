/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

extern u16 **D_0021E6F4;
extern s32 D_0021E6F8;
extern char *D_00223190;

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
        entry = D_0021E6F4[group];
        while (entry != 0 && (((s16 *)entry)[-1] >= 0 || entry == D_0021E6F4[group])
               && (point = D_00223190 + (*entry & 0x7FFF) * 64) != 0) {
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
        for (i = 0; i < D_0021E6F8; i++) {
            u16 *e = D_0021E6F4[i];
            char *p;
            while (e != 0 && (((s16 *)e)[-1] >= 0 || e == D_0021E6F4[i])
                   && (p = D_00223190 + (*e & 0x7FFF) * 64) != 0) {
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
