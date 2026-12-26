/* cflags: -G32 -fno-opt-stack @divpad */
/* C adapted from OpenRAC/rac3-decomp func_00186508. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern s32 voice_vu_mode[];
extern void *voice_clear_memory(void *, s32, s32);
extern void voice_vu_forward_fft(f32 *, f32 *, s32);
extern void voice_real_fft(f32 *, f32 *, s32);

/* Transforms the order+1 predictor coefficients and writes the squared magnitude of the response
   at count points. */
void voice_prediction_power(f32 *coeff, s32 order, f32 *out, s32 count) {
    f32 real[65];
    f32 imag[65];
    f32 *r = real;
    f32 *p = imag;
    s32 bin = (order + 1) >> 1;
    s32 i;
    s32 step;
    s32 position;
    f32 fraction;
    f32 x;
    f32 y;

    for (i = 0; i < bin; i++) {
        *r++ = coeff[2 * i];
        *p++ = coeff[2 * i + 1];
    }
    if ((bin << 1) != order + 1) {
        *r++ = coeff[i * 2];
        *p++ = 0.0f;
        i++;
    }
    voice_clear_memory(r, 0, (65 - i) * sizeof(f32));
    voice_clear_memory(p, 0, (65 - i) * sizeof(f32));
    if (voice_vu_mode[0] > 0) {
        voice_vu_forward_fft(real, imag, 128);
    } else {
        voice_real_fft(real, imag, 128);
    }

    fraction = (64.0f / count) * 32768.0f;
    step = (s32)(fraction > 0.0f ? fraction + 0.5f : fraction - 0.5f);
    for (i = 0; i < count - 1; i++) {
        position = step * i + 0x4000;
        bin = position >> 15;
        x = real[bin];
        y = imag[bin];
        out[i] = x * x + y * y;
    }
    bin = (step * i + 0x4000) >> 15;
    if (bin >= 64) {
        out[i] = out[i - 1];
    } else {
        x = real[bin];
        y = imag[bin];
        out[i] = x * x + y * y;
    }
}
