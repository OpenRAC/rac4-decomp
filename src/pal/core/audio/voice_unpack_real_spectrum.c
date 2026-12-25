#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern f32 voice_twiddles_256[];
extern f32 voice_twiddles_other[];

/* Splits count complex bins into the spectrum of twice as many real samples, combining mirrored
   bins with the twiddle table for count, and negates the last imaginary bin. */
void voice_unpack_real_spectrum(f32 *re, f32 *im, s32 count) {
    f32 *a = re;
    f32 *b = re + count;
    f32 *c = im;
    f32 *d = im + count;
    f32 *twiddles;
    f32 ar, ci, br, di, sr, dr, si, dd, cs, sn, t0, t1;
    s32 i;

    ar = *a;
    ci = *c;
    *a++ = ar + ci;
    *b-- = ar - ci;
    *c++ = 0.0f;
    *d-- = 0.0f;
    if (count == 0x100) {
        twiddles = voice_twiddles_256;
    } else {
        twiddles = voice_twiddles_other;
    }
    count >>= 1;
    for (i = 1; i < count; i++) {
        ar = *a;
        ci = *c;
        br = *b;
        di = *d;
        dr = (ar - br) * 0.5f;
        si = (ci + di) * 0.5f;
        cs = *twiddles++;
        sn = *twiddles++;
        dd = ci - di;
        sr = ar + br;
        t1 = si * cs + dr * sn;
        t0 = dr * cs - si * sn;
        sr *= 0.5f;
        dd *= 0.5f;
        *a++ = sr + t1;
        *b-- = sr - t1;
        *c++ = dd - t0;
        *d-- = -(dd + t0);
    }
    im[i] = -im[i];
}
