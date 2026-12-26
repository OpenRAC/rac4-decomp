/* cflags: -G32 -fno-opt-stack */
/* C adapted from OpenRAC/rac3-decomp func_00186380. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_vu_mode[];
extern void *voice_clear_memory(void *, s32, s32);
extern void voice_vu_inverse_fft(f32 *, f32 *, s32);
extern void voice_inverse_real_fft(f32 *, f32 *, s32);

/* Resamples count energy bins and inverse transforms them to get the correlations for lags 0
   through order. */
void voice_spectrum_correlation(f32 *energy, s32 count, f32 *out, s32 order) {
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
    voice_clear_memory(imag, 0, sizeof(imag));
    if (voice_vu_mode[0] > 0) {
        voice_vu_inverse_fft(real, imag, 128);
    } else {
        voice_inverse_real_fft(real, imag, 128);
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
