/* cflags: -G64 -fno-opt-stack @divpad */
/* C adapted from OpenRAC/rac3-decomp func_00187E00. */
#include "common.h"

extern s32 D_0016F750[];
extern void func_0014D058(f32 *, f32 *);
extern f32 func_00147E00(f32);
extern void *func_001480F8(void *, s32, s32);
extern void func_00147A60(f32 *, f32 *, s32);
extern void func_00147030(f32 *, f32 *, s32);
extern void func_0014A6C8(f32 *, s32, f32 *, f32 *, f32 *);
extern f32 func_00147DE0(f32);

void func_0014B008(f32 *spectrum, s32 order, f32 *gain, f32 *coeff, f32 *reflection) {
    f32 corr[16];
    f32 real[65];
    f32 imag[65];
    f32 residual;
    f32 *src;
    f32 *realBin;
    f32 *out;
    f32 *imagBin;
    s32 pairs;
    s32 i;

    func_0014D058(spectrum, spectrum);
    src = spectrum;
    realBin = real;
    for (i = 0; i < 256; i += 4) {
        *realBin++ = func_00147E00(*src);
        src += 4;
    }
    *realBin = func_00147E00(spectrum[255]);
    func_001480F8(imag, 0, sizeof(imag));
    if (D_0016F750[0] > 0) {
        func_00147A60(real, imag, 128);
    } else {
        func_00147030(real, imag, 128);
    }
    realBin = real;
    imagBin = imag;
    out = corr;
    *out++ = *realBin++ * 0.0078125f;
    *out++ = *imagBin++ * 0.0078125f * 0.999999f;
    pairs = order >> 1;
    for (i = 0; i < pairs; i++) {
        *out++ = *realBin++ * 0.0078125f * 0.999999f;
        *out++ = *imagBin++ * 0.0078125f * 0.999999f;
    }
    if ((pairs << 1) != order) {
        *out = *realBin * 0.0078125f * 0.999999f;
    }
    func_0014A6C8(corr, order, coeff, reflection, &residual);
    *gain = func_00147DE0(residual) * 0.5f;
}
