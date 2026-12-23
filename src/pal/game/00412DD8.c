/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515258. */
#include "common.h"

typedef struct {
    s32 cap;
    s32 size;
    unsigned long *data;
} S;

extern unsigned long __muldi3(unsigned long, unsigned long);

void func_00412DD8__pal(unsigned long x, void *a, s32 aoff, s32 n, void *r, s32 roff) {
    unsigned long *ap;
    unsigned long *rp;
    unsigned long carry;
    unsigned long xl;
    unsigned long xh;
    unsigned long yl;
    unsigned long yh;
    unsigned long hh;
    unsigned long lh;
    unsigned long mid;
    unsigned long lo;
    unsigned long v;
    s32 i;

    carry = 0;
    ap = ((S *)a)->data + aoff;
    rp = ((S *)r)->data + roff;
    for (i = 0; i < n; i++) {
        xl = x & 0xFFFFFFFF;
        xh = x >> 32;
        yl = ap[i] & 0xFFFFFFFF;
        yh = ap[i] >> 32;
        lo = __muldi3(xl, yl);
        hh = __muldi3(xh, yh);
        lh = __muldi3(xl, yh);
        mid = lh + __muldi3(yl, xh);
        if (mid < lh) {
            hh += 0x100000000;
        }
        hh += mid >> 32;
        mid <<= 32;
        lo = lo + mid;
        if (lo < mid) {
            hh++;
        }
        v = rp[i];
        lo += v;
        if (lo < v) {
            hh++;
        }
        lo += carry;
        if (lo < carry) {
            hh++;
        }
        rp[i] = lo;
        carry = hh;
    }
    rp[i] += carry;
    if (rp[i] < carry) {
        i++;
        while (rp[i] == 0xFFFFFFFFFFFFFFFF) {
            rp[i] = 0;
            i++;
        }
        rp[i]++;
    }
}
