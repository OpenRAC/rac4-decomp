/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 14/180 (7 words differ).
 * First differing words at +0x40, +0x50, +0x7C, +0x80.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004C7E68 nonmatching/pal/shared/func_L01_004C7E68.c --diff
 */
#include "vu0.h"

extern f32 func_004748C0(vu0_q, s32, s32, f32, f32);
extern void func_L01_004C7F48(u8 *, s32);

void func_L01_004C7E68(u8 *arg0) {
    u8 *ptr0;
    f32 scalar1;
    vu0_q vec2;

    if (arg0 == 0) {
        goto block41;
    }
    ptr0 = *(u8 **)(arg0 + 0xAC);
    if (ptr0 == 0) {
        goto block41;
    }
    *(s32 *)(ptr0 + 0xF0) = 0;
    scalar1 = func_004748C0(*(vu0_q *)(arg0 + 0x10), 0, 0, 0.5f, 32.0f);
    vec2 = *(vu0_q *)(arg0 + 0x10);
    if ((__builtin_fabsf((vec_z(vec2) - scalar1)) < 3.0f) == 0) {
        goto block39;
    }
    *(vu0_q *)(arg0 + 0x10) = vu0_set_zf(vec2, scalar1);
    func_L01_004C7F48(arg0, 1);
    goto block42;
block39:;
    func_L01_004C7F48(arg0, 5);
block41:;
block42:;
}
