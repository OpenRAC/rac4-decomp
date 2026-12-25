/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

/* Writes the squared magnitude of each of count complex values, real parts in real and imaginary
   in imag, to energy. */
void voice_complex_energy(f32 *real, f32 *imag, s32 count, f32 *energy) {
    f32 *re;
    f32 *im;
    f32 *dst;
    f32 y;
    f32 x;
    s32 left;

    re = real;
    im = imag;
    left = count;
    dst = energy;
    if (left > 0) {
        do {
            x = *re;
            left -= 1;
            y = *im;
            re += 1;
            im += 1;
            *dst = (x * x) + (y * y);
            dst += 1;
        } while (left > 0);
    }
}
