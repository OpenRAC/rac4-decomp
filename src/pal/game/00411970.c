/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00513DF0. */
#include "common.h"

extern long __udivdi3(long, long);
extern unsigned long __muldi3(unsigned long, unsigned long);

void func_00411970__pal(unsigned long d, unsigned long h, unsigned long l, unsigned long *qp, unsigned long *rp) {
    unsigned long dh;
    unsigned long dl;
    unsigned long q;
    unsigned long ql;
    unsigned long qh;
    unsigned long lo;
    unsigned long hi;
    unsigned long m;
    unsigned long t;
    unsigned long nh;
    unsigned long nl;
    unsigned long s;

    dh = d >> 32;
    nl = (h << 32) | (l >> 32);
    dl = d & 0xFFFFFFFF;
    nh = h >> 32;
    q = __udivdi3(h, dh);
    ql = q & 0xFFFFFFFF;
    qh = q >> 32;
    lo = __muldi3(ql, dl);
    hi = __muldi3(qh, dh);
    t = __muldi3(ql, dh);
    m = __muldi3(dl, qh);
    s = t + m;
    if (s < t) {
        hi += (unsigned long) 1 << 32;
    }
    hi += s >> 32;
    s <<= 32;
    lo += s;
    hi += lo < s;
    while (hi > nh || (hi == nh && lo > nl)) {
        q--;
        if (lo >= d) {
            lo -= d;
        } else {
            hi--;
            lo = ~(d - lo) + 1;
        }
    }
    *rp = (lo <= nl) ? nl - lo : ~(lo - nl) + 1;
    *qp = q;
}
