/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

void voice_complex_fft_unavailable(s32, s32, s32);
void voice_unpack_real_spectrum(s32, s32, s32);

/* Runs the software complex transform on half of the length-arg2 window, then unpacks the real
   spectrum. */
void voice_window_fft(s32 real, s32 imag, s32 length) {
    s32 half = length / 2;

    voice_complex_fft_unavailable(real, imag, half);
    voice_unpack_real_spectrum(real, imag, half);
}
