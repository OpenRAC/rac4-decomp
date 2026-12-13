/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 21/112 (17 words differ).
 * First differing words at +0x4, +0x10, +0x14, +0x18.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L05_004DF398 nonmatching/pal/shared/func_L05_004DF398.c --diff
 */
#include "vu0.h"

extern void func_00474368(u8 *, s32, s32);

void func_L05_004DF398(u8 *arg0) {
    u8 *ptr0;
    u8 *ptr1;
    f32 scalar2;
    vu0_q vec3;

    ptr0 = *(u8 **)(arg0 + 0xAC);
    ptr1 = *(u8 **)(ptr0 + 0x278);
    scalar2 = *(f32 *)(ptr0 + 0x90);
    *(s32 *)(ptr0 + 0x260) = 0;
    *(u16 *)(ptr0 + 0x270) = 0;
    *(f32 *)(ptr1 + 0x2E8) = scalar2;
    *(f32 *)(ptr1 + 0x2EC) = (f32)(*(s32 *)(ptr0 + 0x94));
    *(s32 *)(ptr0 + 0x148) = 10;
    vec3 = *(vu0_q *)(ptr1 + 0x270);
    *(vu0_q *)(arg0 + 0x10) = vec3;
    *(vu0_q *)(arg0 + 0x10) = vu0_sub_z(vec3, vu0_scalar(0x3F800000));
    *(vu0_q *)(arg0 + 0xF0) = *(vu0_q *)(ptr1 + 0x280);
    func_00474368(arg0, 1, -1);
}
