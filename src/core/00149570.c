/* cflags: -G32 -fno-opt-stack */
/* C adapted from OpenRAC/rac3-decomp func_00186380. */
#include "common.h"

extern s32 D_0016F750[];
extern void *func_001480F8(void *, s32, s32);
extern void func_00147A60(f32 *, f32 *, s32);
extern void func_00147030(f32 *, f32 *, s32);

void func_00149570(f32 *energy, s32 count, f32 *out, s32 order) {
    f32 real[65];
    f32 imag[65];
    f32 *r;
    f32 *p;
    f32 fraction = (count * 0.015625f) * 32768.0f;
    s32 step = (s32)(fraction > 0.0f ? fraction + 0.5f : fraction - 0.5f);
    s32 length;
    s32 pairs;
    s32 i;

    length = order + 1;
    r = real;

    *r++ = 0.0f;
    for (i = 1; i < 64; i++) {
        *r++ = energy[(i * step + 0x4000) >> 15];
    }
    *r = 0.0f;
    func_001480F8(imag, 0, sizeof(imag));
    if (D_0016F750[0] > 0) {
        func_00147A60(real, imag, 128);
    } else {
        func_00147030(real, imag, 128);
    }

    r = real;
    p = imag;
    pairs = length >> 1;
    for (i = 0; i < pairs; i++) {
        *out++ = *r++ * 0.0078125f;
        *out++ = *p++ * 0.0078125f;
    }
    if ((pairs << 1) != length) {
        *out = *r * 0.0078125f;
    }
}
