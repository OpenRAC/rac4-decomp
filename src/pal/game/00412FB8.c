/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515438. */
#include "common.h"

typedef struct { s32 cap; s32 n; unsigned long *d; } S;
extern unsigned long __muldi3(unsigned long, unsigned long);

void func_00412FB8__pal(S *a, S *b) {
    unsigned long c;
    s32 i;
    s32 k;
    unsigned long *r;
    unsigned long *ad;
    unsigned long *ap;
    unsigned long *rp;
    unsigned long x, lo, hi, l, h, m, m2;
    c = 0;
    i = 0;
    r = b->d;
    ad = a->d;
    k = 0;
    if (a->n > 0) {
        ap = ad;
        rp = r;
        do {
            x = *ap++;
            lo = x & 0xFFFFFFFFUL;
            hi = x >> 32;
            k += 2;
            l = __muldi3(lo, lo);
            h = __muldi3(hi, hi);
            m = __muldi3(lo, hi);
            m2 = m << 1;
            if (m2 < m) h += (unsigned long)1 << 32;
            h += m2 >> 32;
            m2 <<= 32;
            l += m2;
            h += l < m2;
            l += rp[0];
            h += l < rp[0];
            l += c;
            h += l < c;
            rp[0] = l;
            i++;
            h += rp[1];
            c = h < rp[1];
            rp[1] = h;
            rp += 2;
        } while (i < a->n);
    }
    if (c) {
        while (r[k] == (unsigned long)-1) {
            r[k] = 0;
            k++;
        }
        r[k]++;
    }
}
