/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
/* PAL SCES_532.85 near miss. BYTES 5/136 (2 words differ).
 * First differing words at +0x60, +0x64.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00451518 nonmatching/pal/shared/func_L01_00451518.c --diff
 */
#include "vu0.h"

void func_L01_00451518(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, f32 f0) {
    union {
        vu0_q q;
        f32 x;
    } slot0;
    vu0_q vec1;
    vu0_q vec2;
    vu0_q vec3;

    vec1 = *(vu0_q *)(arg0);
    vec2 = vu0_sub_xyz(*(vu0_q *)(arg1), vec1);
    slot0.q = vu0_dot_xyz(vec2, vec2);
    vec3 = vu0_scale_f(vec2, ((f0 / (vec_x(slot0.q) + f0)) - 0.5f));
    if (arg2 != 0) {
        *(vu0_q *)(arg0) = vu0_sub_xyz(vec1, vec3);
    }
    if (arg3 != 0) {
        *(vu0_q *)(arg1) = vu0_add_xyz(*(vu0_q *)(arg1), vec3);
    }
}
