#include "common.h"
#include "names/pal/core.h"

extern void voice_vu_real_fft(f32 *arg0, f32 *arg1, s32 arg2);

/* VU version of voice_prepare_spectrum: splits arg1 alternating samples into real and imaginary
   arrays of 256 with wrapping and zero fill, then transforms half of length 1 shifted by arg2. */
void voice_vu_window_fft(const f32 *samples, s32 count, s32 bits, f32 *real, f32 *imag) {
    s32 quarter = count >> 2;
    s32 half = count >> 1;
    s32 length = 1 << bits;
    f32 *real_dst = real + (0x100 - quarter);
    f32 *imag_dst = imag + (0x100 - quarter);
    s32 i;

    for (i = 0; i < quarter; i++) {
        *real_dst++ = *samples++;
        *imag_dst++ = *samples++;
    }
    real_dst = real;
    imag_dst = imag;
    for (i = 0; i < (count - quarter * 2) >> 1; i++) {
        *real_dst++ = *samples++;
        *imag_dst++ = *samples++;
    }
    if (count != half * 2) {
        i++;
        *real_dst++ = *samples;
        *imag_dst++ = 0.0f;
    }
    for (; i < 0x100 - quarter; i++) {
        *real_dst++ = 0.0f;
        *imag_dst++ = 0.0f;
    }
    voice_vu_real_fft(real, imag, length / 2);
}
