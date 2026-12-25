/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00513DF0. */
#include "common.h"
#include "names/pal/game.h"

extern long __udivdi3(long, long);
extern unsigned long __muldi3(unsigned long, unsigned long);

/* Divides h and the top half of low by divisor to get one 32-bit quotient digit: estimates it from the
   upper half of divisor, then corrects it downwards. Stores quotient and remainder. */
void div_128_by_64_half(unsigned long divisor, unsigned long high, unsigned long low, unsigned long *quotient, unsigned long *remainder) {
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

    dh = divisor >> 32;
    nl = (high << 32) | (low >> 32);
    dl = divisor & 0xFFFFFFFF;
    nh = high >> 32;
    q = __udivdi3(high, dh);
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
        if (lo >= divisor) {
            lo -= divisor;
        } else {
            hi--;
            lo = ~(divisor - lo) + 1;
        }
    }
    *remainder = (lo <= nl) ? nl - lo : ~(lo - nl) + 1;
    *quotient = q;
}
