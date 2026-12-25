/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515258. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    unsigned long *words;
} BigInt;

extern unsigned long __muldi3(unsigned long, unsigned long);

/* Multiplies a run of words from one big number by a factor and adds the products into the
   result at an offset, carrying into the higher words. */
void bn_mul_add_word(unsigned long factor, void *source, s32 source_offset, s32 count, void *result, s32 result_offset) {
    unsigned long *source_words;
    unsigned long *result_words;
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
    source_words = ((BigInt *)source)->words + source_offset;
    result_words = ((BigInt *)result)->words + result_offset;
    for (i = 0; i < count; i++) {
        xl = factor & 0xFFFFFFFF;
        xh = factor >> 32;
        yl = source_words[i] & 0xFFFFFFFF;
        yh = source_words[i] >> 32;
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
        v = result_words[i];
        lo += v;
        if (lo < v) {
            hh++;
        }
        lo += carry;
        if (lo < carry) {
            hh++;
        }
        result_words[i] = lo;
        carry = hh;
    }
    result_words[i] += carry;
    if (result_words[i] < carry) {
        i++;
        while (result_words[i] == 0xFFFFFFFFFFFFFFFF) {
            result_words[i] = 0;
            i++;
        }
        result_words[i]++;
    }
}
