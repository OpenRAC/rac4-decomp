/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00513B90. */
#include "common.h"
#include "names/game.h"

extern void func_00410468(s32 *);
extern s32 bigint_shift_words_right();
extern void bigint_free(void *);
extern s32 bigint_copy(void *, void *);
extern s32 bigint_grow_discard(s32, void *);

typedef struct {
    s32 capacity;
    s32 count;
    unsigned long *words;
    s32 fC;
} BigInt;

extern void div_128_by_64(unsigned long, unsigned long, unsigned long, unsigned long *, unsigned long *);
extern s32 bigint_mul(void *, void *, void *, s32);

/* Estimates one quotient word of a big-number division and multiplies it back by the divisor. */
s32 bigint_estimate_quotient_digit(void *dividend, void *divisor, void *digit, void *product) {
    BigInt *a = dividend;
    BigInt *b = divisor;
    BigInt *q = digit;
    BigInt *r = product;
    BigInt x;
    BigInt y;
    unsigned long estimate;
    unsigned long estimate_rest;
    s32 m, n;
    s32 k, c, k2, c2;
    s32 error;

    func_00410468((s32 *) &x);
    func_00410468((s32 *) &y);
    goto test;
body:
    if ((error = bigint_copy(a, &x)) != 0) goto end;
    if ((error = bigint_copy(b, &y)) != 0) goto end;
    k = m - 3;
    if (k >= 0) c = k; else c = 0;
    bigint_shift_words_right(c, &x);
    k2 = n - 2;
    if (k2 >= 0) c2 = k2; else c2 = 0;
    bigint_shift_words_right(c2, &y);
    div_128_by_64(y.words[y.count - 1], x.words[x.count - 1], x.words[x.count - 2], &estimate, &estimate_rest);
    q->words[0] = estimate;
    q->count = 1;
    bigint_mul(q, b, r, 1);
    goto end;
test:
    n = b->count;
    m = a->count;
    if (n < m) goto body;
    if (r->capacity <= 0) {
        if ((error = bigint_grow_discard(2, r)) != 0) goto end;
    }
    r->words[0] = 0;
    r->count = 1;
    if (q->capacity <= 0) {
        if ((error = bigint_grow_discard(2, q)) != 0) goto end;
    }
    q->words[0] = 0;
    q->count = 1;
    error = 0;
end:
    bigint_free(&x);
    bigint_free(&y);
    return error;
}
