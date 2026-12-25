/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515438. */
#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 capacity; s32 count; unsigned long *words; } BigInt;
extern unsigned long __muldi3(unsigned long, unsigned long);

/* Adds the square of every word of the source into the result at twice the word's position, with
   carry: the diagonal terms of a squaring. */
void bigint_square_words(BigInt *source, BigInt *result) {
    unsigned long carry;
    s32 i;
    s32 k;
    unsigned long *r;
    unsigned long *ad;
    unsigned long *ap;
    unsigned long *rp;
    unsigned long x, lo, hi, l, h, m, m2;
    carry = 0;
    i = 0;
    r = result->words;
    ad = source->words;
    k = 0;
    if (source->count > 0) {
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
            l += carry;
            h += l < carry;
            rp[0] = l;
            i++;
            h += rp[1];
            carry = h < rp[1];
            rp[1] = h;
            rp += 2;
        } while (i < source->count);
    }
    if (carry) {
        while (r[k] == (unsigned long)-1) {
            r[k] = 0;
            k++;
        }
        r[k]++;
    }
}
