#include "common.h"

extern f32 D_0019E930[];
extern f32 D_0019ED28[];

/* Combines the mirrored bins of a real spectrum, real parts in arg0 and imaginary parts in arg1, into the packed form
 * that the inverse transform of arg2 complex values takes, with the twiddle table for that size. */
void func_001471C0(f32 *arg0, f32 *arg1, s32 arg2) {
    f32 *a = arg0;
    f32 *b = arg0 + arg2;
    f32 *c = arg1;
    f32 *d = arg1 + arg2;
    f32 *table;
    f32 ar, ci, br, di, sr, dr, si, dd, cs, sn, t0, t1;
    s32 i;

    ar = *a;
    ci = *c;
    br = *b--;
    di = *d--;
    *a++ = (ar + br) - (ci + di);
    *c++ = (ar - br) + (ci - di);
    if (arg2 == 0x100) {
        table = D_0019E930;
    } else {
        table = D_0019ED28;
    }
    arg2 >>= 1;
    arg0[arg2] += arg0[arg2];
    arg1[arg2] += arg1[arg2];
    for (i = 1; i < arg2; i++) {
        ar = *a;
        ci = *c;
        br = *b;
        cs = *table++;
        sr = ar + br;
        dr = ar - br;
        di = *d;
        si = ci + di;
        dd = ci - di;
        sn = *table++;
        t0 = si * cs;
        t0 -= dr * sn;
        t1 = dr * cs + si * sn;
        *a++ = sr - t0;
        *c++ = dd + t1;
        *b-- = sr + t0;
        *d-- = -(dd - t1);
    }
}
