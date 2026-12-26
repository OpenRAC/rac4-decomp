/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

void voice_pack_real_spectrum(s32, s32, s32);
void voice_vu_complex_fft(s32, s32, s32);

/* Repacks a length-arg2 spectrum and runs the VU transform with the two arrays swapped. */
void voice_vu_inverse_fft(s32 real, s32 imag, s32 length) {
    s32 half = length / 2;

    voice_pack_real_spectrum(real, imag, half);
    voice_vu_complex_fft(imag, real, half);
}
