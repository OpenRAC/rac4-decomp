/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern u64 func_0012FE48(u64, u64);
u64 func_L00_00539520(u64 *, u64 *, s32, u64);
void bn_sub_words(u64 *, u64 *, u64 *, s32);

/* Montgomery reduction of a (2n words) by modulus `modulus` into result */
void bn_mont_reduce_words(u64 *result, u64 *a, u64 *modulus, s32 n, u64 n0) {
    u64 *hi;
    u64 carry;
    u64 v;
    u64 t;
    s32 i;

    hi = a + n;
    carry = 0;
    for (i = 0; i < n; i++) {
        v = func_L00_00539520(a, modulus, n, func_0012FE48(*a, n0));
        a++;
        v += carry;
        carry = v < carry;
        t = *hi + v;
        carry += t < v;
        *hi = t;
        hi++;
    }
    i = n - 1;
    if (carry == 0) {
        if (a[i] == modulus[i] && i > 0) {
            do {
                i--;
            } while (i > 0 && a[i] == modulus[i]);
        }
        carry = a[i] >= modulus[i];
    }
    if (carry) {
        bn_sub_words(result, a, modulus, n);
        return;
    }
    for (i = 0; i < n; i++) {
        result[i] = a[i];
    }
}
