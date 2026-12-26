/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

void voice_pack_real_spectrum(s32, s32, s32);
void voice_complex_fft_unavailable(s32, s32, s32);

/* Repacks a length-arg2 spectrum and runs the software complex transform with the two arrays
   swapped. */
void voice_inverse_real_fft(s32 real, s32 imag, s32 length) {
    s32 half = length / 2;

    voice_pack_real_spectrum(real, imag, half);
    voice_complex_fft_unavailable(imag, real, half);
}
