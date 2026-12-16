/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
/* PAL SCES_532.85 near miss. BYTES 26/260 (13 words differ).
 * First differing words at +0x4, +0x8, +0x10, +0x14.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00708810 nonmatching/pal/shared/func_L00_00708810.c --diff
 */
#include "vu0.h"

extern f32 func_00454170(f32);

f32 func_L00_00708810(u8 *arg0, u8 *arg1, u8 *arg2) {
    u8 scratch[0x40] __attribute__((aligned(16)));
    vu0_q vec1, weight;
    vu0_q vec2;
    vu0_q vec3;
    vu0_q vec4;
    vu0_q vec5;
    vu0_q vec6;
    vu0_q vec7;
    f32 scalar8;

    vec1 = *(vu0_q *)(arg1);
    vec2 = vu0_ones();
    vec3 = vu0_sub_xyz(*(vu0_q *)(arg0), vec1);
    weight = vec2;
    vec4 = vu0_sub_xyz(*(vu0_q *)(arg2), vec1);
    vu0_unit_direction((vu0_q *)(scratch + 0x20), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10),
                       vu0_sum_scheduled_xyz(vu0_mul(vec3, vec3), vec2), vec3);
    vec5 = *(vu0_q *)(scratch + 0x20);
    vec6 = vu0_reduce_xyz(vu0_mul(vec4, vec4), weight);
    vu0_unit_direction((vu0_q *)(scratch + 0x30), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10), vec6, vec4);
    vec7 = vu0_reduce_xyz(vu0_mul(vec5, *(vu0_q *)(scratch + 0x30)), weight);
    *(vu0_q *)(scratch) = vec7;
    scalar8 = func_00454170(vec_x(vec7));
    return (1.57079637f - scalar8);
}
