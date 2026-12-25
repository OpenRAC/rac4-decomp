#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern f32 voice_twiddles_256[];
extern f32 voice_twiddles_other[];

/* Combines the mirrored bins of a real spectrum, real parts in re and imaginary parts in im, into the packed form
 * that the inverse transform of count complex values takes, with the twiddle table for that size. */
void voice_pack_real_spectrum(f32 *re, f32 *im, s32 count) {
    f32 *a = re;
    f32 *b = re + count;
    f32 *c = im;
    f32 *d = im + count;
    f32 *twiddles;
    f32 ar, ci, br, di, sr, dr, si, dd, cs, sn, t0, t1;
    s32 i;

    ar = *a;
    ci = *c;
    br = *b--;
    di = *d--;
    *a++ = (ar + br) - (ci + di);
    *c++ = (ar - br) + (ci - di);
    if (count == 0x100) {
        twiddles = voice_twiddles_256;
    } else {
        twiddles = voice_twiddles_other;
    }
    count >>= 1;
    re[count] += re[count];
    im[count] += im[count];
    for (i = 1; i < count; i++) {
        ar = *a;
        ci = *c;
        br = *b;
        cs = *twiddles++;
        sr = ar + br;
        dr = ar - br;
        di = *d;
        si = ci + di;
        dd = ci - di;
        sn = *twiddles++;
        t0 = si * cs;
        t0 -= dr * sn;
        t1 = dr * cs + si * sn;
        *a++ = sr - t0;
        *c++ = dd + t1;
        *b-- = sr + t0;
        *d-- = -(dd - t1);
    }
}
