/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 20/248 (20 words differ).
 * First differing words at +0x4, +0x8, +0x10, +0x18.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_005D2928 nonmatching/pal/shared/func_L01_005D2928.c --diff
 */
#include "common.h"

extern void *func_L00_005083A8(s32);
extern void func_L00_00619460(void *, void *, void *, s32, f32, s32, s32, f32, s32, s32, s32, u8, s32, f32);

void *func_L01_005D2928(void *pos, void *owner, s32 a, f32 x, s32 b, s32 index, f32 y, s32 c, s32 d, s32 e, u8 f, s32 g, f32 z) {
    void *p = func_L00_005083A8(0x59);
    if (p)
        func_L00_00619460(p, pos, owner, a, x, b, index, y, c, d, e, f, g, z);
    return p;
}
