/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 16/92 (4 words differ).
 * First differing words at +0x28, +0x2C, +0x30, +0x34.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_004EB098 nonmatching/pal/game/func_004EB098.c --diff
 */
#include "vu0.h"

extern void func_004EB0F8(s32, u8 *, s32);

void func_004EB098(s32 arg0, u8 *arg1, f32 f0) {
    u8 scratch[0x10] __attribute__((aligned(16)));
    vu0_q vec1;
    vu0_q vec2;
    vu0_q vec3;
    vu0_q vec4;

    func_004EB0F8(arg0, scratch, 0);
    vec1 = *(vu0_q *)(scratch);
    vec2 = vu0_scale_f(vec1, f0);
    vec3 = *(vu0_q *)(arg1);
    vec4 = vu0_sub_xyz(vec3, vec2);
    *(vu0_q *)(scratch) = vec2;
    *(vu0_q *)(arg1) = vec4;
}
