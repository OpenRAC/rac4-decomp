/* cflags: -fno-opt-stack */
/* Not matched: PAL SCES_532.85.
 * BYTES 10/388 (4 words differ).
 * The im address (addiu $s1,$sp,0x110) is scheduled after the pos init instead of before it, and the D_0016F7D0
 * address uses lui $v0 where retail has lui $v1.
 * Reproduce: python3 tools/check_func.py --version pal func_00149570 nonmatching/pal/core/func_00149570.c --diff
 */
#include "common.h"

extern s32 D_0016F7D0;

void func_001480F8(void *, s32, s32);
void func_00147030(s32, s32, s32);
void func_00147A60(s32, s32, s32);

void func_00149570(f32 *arg0, s32 arg1, f32 *arg2, s32 arg3) {
    f32 re[65];
    f32 im[65];
    f32 x;
    f32 *p;
    f32 *q;
    s32 step;
    s32 pos;
    s32 count;
    s32 half;
    s32 i;

    x = (f32)arg1 * 0.015625f * 32768.0f;
    if (0.0f < x) {
        step = x + 0.5f;
    } else {
        step = x - 0.5f;
    }
    re[0] = 0.0f;
    count = arg3 + 1;
    p = &re[1];
    pos = step + 0x4000;
    for (i = 0; i < 63; i++) {
        *p++ = arg0[pos >> 15];
        pos += step;
    }
    *p = 0.0f;
    func_001480F8(im, 0, sizeof(im));
    if (D_0016F7D0 > 0) {
        func_00147A60((s32)re, (s32)im, 0x80);
    } else {
        func_00147030((s32)re, (s32)im, 0x80);
    }
    half = count >> 1;
    p = re;
    q = im;
    for (i = 0; i < half; i++) {
        *arg2++ = *p++ * 0.0078125f;
        *arg2++ = *q++ * 0.0078125f;
    }
    if (half * 2 != count) {
        *arg2 = *p * 0.0078125f;
    }
}
