/* cflags: -G64 -fno-opt-stack @divpad */
/* C adapted from OpenRAC/rac3-decomp func_00187E00. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_vu_mode[];
extern void voice_warp_spectrum(f32 *, f32 *);
extern f32 voice_fast_pow2(f32);
extern void *voice_clear_memory(void *, s32, s32);
extern void voice_vu_inverse_fft(f32 *, f32 *, s32);
extern void voice_inverse_real_fft(f32 *, f32 *, s32);
extern void voice_levinson_durbin(f32 *, s32, f32 *, f32 *, f32 *);
extern f32 voice_fast_log2(f32);

/* Derives the gain, predictor and reflection coefficients of the given order from a spectrum
   through an inverse transform and autocorrelation. */
void voice_analyze_predictor(f32 *spectrum, s32 order, f32 *gain, f32 *coeff, f32 *reflection) {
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

    voice_warp_spectrum(spectrum, spectrum);
    src = spectrum;
    realBin = real;
    for (i = 0; i < 256; i += 4) {
        *realBin++ = voice_fast_pow2(*src);
        src += 4;
    }
    *realBin = voice_fast_pow2(spectrum[255]);
    voice_clear_memory(imag, 0, sizeof(imag));
    if (voice_vu_mode[0] > 0) {
        voice_vu_inverse_fft(real, imag, 128);
    } else {
        voice_inverse_real_fft(real, imag, 128);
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
    voice_levinson_durbin(corr, order, coeff, reflection, &residual);
    *gain = voice_fast_log2(residual) * 0.5f;
}
