/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 4/108 (4 words differ).
 * First differing words at +0xC, +0x18, +0x20, +0x40.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004D7930 nonmatching/pal/shared/func_L01_004D7930.c --diff
 */
#include "vu0.h"

extern void func_00474368(u8 *, s32, s32);

void func_L01_004D7930(u8 *arg0) {
    u8 *ptr0;
    u8 *ptr1;
    vu0_q vec2;
    vu0_q vec3;

    ptr0 = *(u8 **)(arg0 + 0xAC);
    ptr1 = *(u8 **)(ptr0 + 0x268);
    *(s32 *)(ptr0 + 0x250) = 0;
    *(s32 *)(ptr0 + 0x260) = 0;
    *(f32 *)(ptr1 + 0x2E8) = 200.0f;
    *(f32 *)(ptr1 + 0x2EC) = 200.0f;
    *(s32 *)(ptr0 + 0x134) = 10;
    vec2 = *(vu0_q *)(ptr1 + 0x270);
    *(vu0_q *)(arg0 + 0x10) = vec2;
    *(vu0_q *)(arg0 + 0x10) = vu0_sub_z(vec2, vu0_scalar(0x3F800000));
    vec3 = *(vu0_q *)(ptr1 + 0x280);
    *(vu0_q *)(arg0 + 0xF0) = vec3;
    func_00474368(arg0, 1, -1);
}
