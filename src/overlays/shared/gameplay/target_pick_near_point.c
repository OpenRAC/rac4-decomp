/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 multiplayer_match_mode;
extern u8 *hero_pointers[];

typedef union { vu0_q q; f32 x; } Norm;

static __inline__ s32 within(Norm *n, vu0_q *t, const vu0_q *p, f32 range) {
    s32 r;
    n->q = vu0_sum_xy(vu0_square(vu0_sub_xyz(*t, *p)));
    r = 1;
    if (!(vu0_read_x(n->q) < range * range)) r = 0;
    return r & 0xFF;
}

static __inline__ s32 ahead(Norm *n, vu0_q *t, const vu0_q *p, f32 range, vu0_q *dir, vu0_q ones) {
    s32 hit = 0;
    n->q = vu0_sum_xy(vu0_square(vu0_sub_xyz(*t, *p)));
    if (vu0_read_x(n->q) < range * range) {
        n->q = vu0_reduce_xyz(vu0_mul(*dir, vu0_sub_xyz(*t, *p)), ones);
        if (0.5f < vu0_read_x(n->q)) {
            hit = 1;
        }
    }
    return hit & 0xFF;
}

/* Sets the target in the moby's pvars: the given object when it is within range of the point
   over the ground (8 units, or 14), otherwise the last hero other than the owner within range
   and in front along dir. */
void target_pick_near_point(u8 *moby, u8 *candidate, vu0_q *point, vu0_q *dir) {
    f32 range = 8.0f;
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 **hero_cursor;
    u8 *p;
    s32 i;
    vu0_q ones;
    Norm norm;

    if (multiplayer_match_mode != 1) {
        range = 14.0f;
    }
    if (candidate && within(&norm, (vu0_q *)(candidate + 0x10), point, range)) {
        *(u8 **)(vars + 8) = candidate;
        return;
    }
    hero_cursor = hero_pointers;
    p = *hero_cursor;
    ones = vu0_ones();
    for (i = 9; i >= 0; i--) {
        if (p && p != *(u8 **)vars) {
            if (ahead(&norm, (vu0_q *)(p + 0xF0), point, range, dir, ones)) {
                *(u8 **)(vars + 8) = *(u8 **)(p + 0x2EF0);
            }
        }
        p = *++hero_cursor;
    }
}
