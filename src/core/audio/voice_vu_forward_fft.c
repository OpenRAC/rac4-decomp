/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

void voice_vu_complex_fft(s32, s32, s32);
void voice_unpack_real_spectrum(s32, s32, s32);

/* Runs the VU transform on half of length `length`, then separates the real spectrum in the two
   arrays. */
void voice_vu_forward_fft(s32 real, s32 imag, s32 length) {
    s32 half = length / 2;

    voice_vu_complex_fft(real, imag, half);
    voice_unpack_real_spectrum(real, imag, half);
}
