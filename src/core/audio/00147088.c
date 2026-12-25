/* cflags: -O2 -G8 -mno-check-zero-division */
#include "common.h"
#include "assert.h"


/* voice_complex_fft_unavailable: Assert unconditionally if the software path requests a complex
 * transform of count real and imaginary pairs. imag is unused. */
void func_00147088(f32 *real, f32 *imag, s32 count) {
    ASSERT(0);
}
