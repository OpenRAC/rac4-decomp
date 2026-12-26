/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Where a line from one point to another meets a plane, as a share of the way; 0 for a line along the plane. */
f32 line_plane_intersect_ratio(const vu0_q *from, const vu0_q *to, const vu0_q *plane) {
    vu0_q sum[1];
    s32 acc;
    f32 slope;

    sum[0] = vu0_sum_acc(vu0_mul(vu0_sub_xyz(*to, *from), *plane), vu0_ones(), acc);
    slope = vu0_read_x(sum[0]);
    if (fabs_asm(slope) - 1e-05f < 0.0f) {
        return 0.0f;
    }
    sum[0] = vu0_sum_acc(vu0_mul(*from, *plane), vu0_ones(), acc);
    return -(vu0_read_x(sum[0]) + vec_w(*plane)) * (1.0f / slope);
}
