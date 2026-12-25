/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern void bn_fix_top(void *p);
extern int bn_expand(int a1, int a2);
extern void func_L00_00538F08(s64 *dst, s64 *a, s32 na, s64 *b, s32 nb);
extern void bn_sqr_normal(u64 *r, u64 *a, s32 n, u64 *t);
extern void bn_mont_reduce_words(u64 *r, u64 *a, u64 *m, s32 n, u64 n0);

/* Montgomery multiplication: multiplies (or squares, when both factors are the same) into a
   scratch number and reduces it into the result. Returns 1, or 0 on allocation failure. */
s32 BN_mod_mul_montgomery(void *result, void *a, void *b, void *mont, s32 *ctx) {
    s32 ok;
    s32 words;
    s32 double_words;
    s32 c;
    s32 var;
    s32 *product;
    s32 *scratch;

    ok = 0;
    words = ((s32 *)mont)[2];
    double_words = words * 2;
    c = ctx[0];
    product = (s32 *)((u8 *)ctx + (c * 0x14 + 4));
    c++;
    scratch = (s32 *)((u8 *)ctx + (c * 0x14 + 4));
    c++;
    ctx[0] = c;
    if ((double_words <= product[2] ? (int)product : bn_expand((int)product, double_words)) == 0) {
        goto end;
    }
    if ((words * 2 <= ((s32 *)result)[2] ? (int)result : bn_expand((int)result, words * 2)) == 0) {
        goto end;
    }
    if (a == b) {
        if ((words * 2 <= scratch[2] ? (int)scratch : bn_expand((int)scratch, words * 2)) == 0) {
            goto end;
        }
        bn_sqr_normal(*(u64 **)product, *(u64 **)a, ((s32 *)a)[1], *(u64 **)scratch);
    } else {
        func_L00_00538F08(*(s64 **)product, *(s64 **)a, ((s32 *)a)[1], *(s64 **)b, ((s32 *)b)[1]);
    }
    for (var = ((s32 *)a)[1] + ((s32 *)b)[1]; var < words * 2; var++) {
        (*(u64 **)product)[var] = 0;
    }
    product[1] = double_words;
    product[3] = 0;
    ok = 1;
    bn_mont_reduce_words(*(u64 **)result, *(u64 **)product, *(u64 **)((u8 *)mont + 0x20), words, *(u64 *)((u8 *)mont + 0x48));
    ((s32 *)result)[3] = 0;
    ((s32 *)result)[1] = words;
    bn_fix_top(result);
end:
    ctx[0] -= 2;
    return ok;
}
