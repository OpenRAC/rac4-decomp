/* Not matching yet: BYTES 6/608 (3 words differ) (tools/try_func.py func_L01_0059F520 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

extern s32 D_0021E878;
extern s32 D_0021E87C;
extern vu0_q D_00222B60[];
extern vu0_q D_00242360[];
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q func_0047ADF0(vu0_q, vu0_q, f32);

static __inline__ void put(vu0_q *out, vu0_q value) {
    *out = value;
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc), saved));
}

/* Returns how far the point is above what lies below it, and gives the point hit (the point itself on a miss). */
f32 func_L01_0059F520(vu0_q point, void *ignore, vu0_q *out) {
    vu0_q end;
    vu0_q start;
    vu0_q line_start;
    vu0_q center;
    vu0_q moved;
    f32 reach;
    f32 height;

    if (D_0021E878 == 0) {
        end = point;
        start = point;
        put(&end, vu0_set_z(point, vu0_const_x(0x3C23D70A)));
        start = vu0_add_z(point, vu0_const_x(0x3F000000));
        if (func_00441088(&start, &end, 2, ignore, 0)) {
            if (out) {
                *out = D_00242360[0];
            }
            {
                f32 *hit = (f32 *)D_00242360;

                return vec_z(point) - hit[2];
            }
        }
        if (out) {
            *out = point;
        }
        return vec_z(point);
    }
    center = D_00222B60[0];
    if (D_0021E87C) {
        center = point;
        center = func_0047ADF0(point, point, -10.0f);
    }
    moved = func_0047ADF0(line_start, point, -0.5f);
    reach = distance(moved, center);
    if (func_00441088(&line_start, &center, 2, ignore, 0)) {
        if (out) {
            *out = D_00242360[0];
        }
        height = distance(moved, D_00242360[0]);
        if (reach < distance(D_00242360[0], center)) {
            height = -height;
        }
        return height;
    }
    if (out) {
        *out = moved;
    }
    return reach;
}
