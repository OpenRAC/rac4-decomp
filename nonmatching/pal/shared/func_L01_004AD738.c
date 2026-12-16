/* PAL SCES_532.85 near miss. BYTES 10/156 (4 words differ).
 * First differing words at +0x6C, +0x70, +0x74, +0x7C.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004AD738 nonmatching/pal/shared/func_L01_004AD738.c --diff
 */
#include "vu0.h"

extern f32 func_00472EB8(f32, f32);

void func_L01_004AD738(u8 *arg0) {
    u8 *ptr0;
    f32 scalar1;
    f32 scalar2;
    f32 scalar3;
    f32 scalar4;
    u64 value5;
    vu0_q vec6;

    ptr0 = *(u8 **)(arg0 + 0xAC);
    scalar1 = func_00472EB8(-3.14159274f, 3.14159274f);
    *(f32 *)(ptr0 + 0x5C0) = scalar1;
    scalar2 = func_00472EB8(-3.14159274f, 3.14159274f);
    *(f32 *)(ptr0 + 0x5C4) = scalar2;
    scalar3 = func_00472EB8(-3.14159274f, 3.14159274f);
    *(f32 *)(ptr0 + 0x5C8) = scalar3;
    scalar4 = func_00472EB8(-3.14159274f, 3.14159274f);
    value5 = vu0_pair(0, 0);
    *(f32 *)(ptr0 + 0x5CC) = scalar4;
    vec6 = vu0_pack(0, value5);
    *(vu0_q *)(ptr0 + 0x5E0) = vec6;
}
