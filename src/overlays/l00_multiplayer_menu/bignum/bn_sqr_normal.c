/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

u64 bn_mul_add_words(u64 *, u64 *, s32, u64);
u64 bn_mul_words(u64 *, u64 *, s32, u64);
void bn_sqr_words(u64 *, u64 *, s32);
void bn_add_words(u64 *, u64 *, u64 *, s32);

/* Squares an n-word array into the 2n-word result, using a scratch array: cross products,
   doubled, plus the word squares. */
void bn_sqr_normal(u64 *result, u64 *a, s32 n, u64 *scratch) {
    s32 m;
    u64 *ap;
    u64 *rp;
    s32 i;
    s32 double_words;

    double_words = n * 2;
    ap = a;
    rp = result + 1;
    m = n - 1;
    result[double_words - 1] = 0;
    result[0] = 0;
    if (m > 0) {
        ap = a + 1;
        rp[m] = bn_mul_words(rp, ap, m, a[0]);
        rp = result + 3;
    }
    for (i = n - 2; i > 0; i--) {
        u64 w = *ap;
        m--;
        ap++;
        rp[m] = bn_mul_add_words(rp, ap, m, w);
        rp += 2;
    }
    bn_add_words(result, result, result, double_words);
    bn_sqr_words(scratch, a, n);
    bn_add_words(result, result, scratch, double_words);
}
