#include "common.h"

extern f32 D_0019E9B0[];
extern f32 D_0019EDA8[];

// Recombines the real (arg0) and imaginary (arg1) halves of a packed real transform with the twiddle table for arg2.
void func_00147098__pal(f32 *arg0, f32 *arg1, s32 arg2) {
    f32 *a = arg0;
    f32 *b = arg0 + arg2;
    f32 *c = arg1;
    f32 *d = arg1 + arg2;
    f32 *table;
    f32 ar, ci, br, di, sr, dr, si, dd, cs, sn, t0, t1;
    s32 i;

    ar = *a;
    ci = *c;
    *a++ = ar + ci;
    *b-- = ar - ci;
    *c++ = 0.0f;
    *d-- = 0.0f;
    if (arg2 == 0x100) {
        table = D_0019E9B0;
    } else {
        table = D_0019EDA8;
    }
    arg2 >>= 1;
    for (i = 1; i < arg2; i++) {
        ar = *a;
        ci = *c;
        br = *b;
        di = *d;
        dr = (ar - br) * 0.5f;
        si = (ci + di) * 0.5f;
        cs = *table++;
        sn = *table++;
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
    arg1[i] = -arg1[i];
}
