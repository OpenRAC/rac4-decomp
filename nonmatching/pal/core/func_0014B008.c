/* cflags: -fno-opt-stack */
/* Not matched: PAL SCES_532.85.
 * BYTES 7/508 (7 words differ).
 * The two hoisted address spills (&out[2] and &power) take swapped stack slots (0x270/0x274),
 * and the D_0016F7D0[0] load uses v0/v1 swapped (retail: lui v1 / lw v0).
 * Reproduce: python3 tools/check_func.py --version pal func_0014B008 nonmatching/pal/core/func_0014B008.c --diff
 */
#include "common.h"

extern s32 D_0016F7D0[];

void func_0014D058(s32 arg0, s32 arg1);
f32 func_00147E00(f32 value);
void func_001480F8(void *, s32, s32);
void func_00147A60(s32 arg0, s32 arg1, s32 arg2);
void func_00147030(s32 arg0, s32 arg1, s32 arg2);
void func_0014A6C8(f32 *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern f32 func_00147DE0(f32 value);

void func_0014B008(f32 *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    f32 out[16];
    f32 re[65];
    f32 im[65];
    f32 power;
    f32 *o;
    f32 *dst;
    f32 *b;
    s32 half;
    s32 i;

    func_0014D058((s32)arg0, (s32)arg0);
    dst = re;
    for (i = 0; i < 255; i += 4) {
        *dst++ = func_00147E00(arg0[i]);
    }
    *dst = func_00147E00(arg0[255]);
    func_001480F8(im, 0, 0x104);
    if (D_0016F7D0[0] > 0) {
        func_00147A60((s32)re, (s32)im, 0x80);
    } else {
        func_00147030((s32)re, (s32)im, 0x80);
    }
    dst = &re[1];
    b = &im[1];
    out[0] = re[0] * (1.0f / 128.0f);
    out[1] = im[0] * (1.0f / 128.0f) * 0.999999f;
    half = arg1 >> 1;
    o = &out[2];
    for (i = 0; i < half; i++) {
        *o++ = *dst++ * (1.0f / 128.0f) * 0.999999f;
        *o++ = *b++ * (1.0f / 128.0f) * 0.999999f;
    }
    if (half * 2 != arg1) {
        *o = *dst * (1.0f / 128.0f) * 0.999999f;
    }
    func_0014A6C8(out, arg1, arg3, arg4, &power);
    *arg2 = func_00147DE0(power) * 0.5f;
}
