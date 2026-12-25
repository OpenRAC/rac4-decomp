/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "vu0.h"
#include "names/pal/levels.h"

/* Writes to the first vector the second one minus the given factor times its component along the
   third (1 flattens it onto the plane, 2 mirrors it). */
void vec_remove_along_axis(u8 *out, u8 *v, u8 *axis, f32 factor) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    vu0_q vec1;
    vu0_q ones;
    vu0_q vec3;
    vu0_q vec4;
    vu0_q vec5;
    vu0_q vec6;
    vu0_q vec7;

    vec1 = *(vu0_q *)(axis);
    ones = vu0_ones();
    vec3 = vu0_copy(ones);
    vec4 = vu0_sum_scheduled_xyz(vu0_mul(vec1, vec1), ones);
    vu0_unit_direction_read_first((vu0_q *)(scratch + 0x20), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10), vec4, vec1);
    vec5 = *(vu0_q *)(v);
    vec6 = *(vu0_q *)(scratch + 0x20);
    vec7 = vu0_reduce_xyz(vu0_mul(vec6, vec5), vec3);
    *(vu0_q *)(scratch) = vec7;
    *(vu0_q *)(out) = vu0_sub_xyz(vec5, vu0_scale_f(vec6, (vec_x(vec7) * factor)));
}
