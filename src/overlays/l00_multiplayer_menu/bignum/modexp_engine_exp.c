/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004FF5A0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"


extern s32 bn_exp_recipe_select(s32 *, s32 *, s32, void *);

extern void libc_memcpy(void *, s32, s32);

typedef unsigned long UL_004FF5A0;
typedef struct { UL_004FF5A0 *d; s32 top; s32 dmax; s32 neg; s32 flags; } BN_004FF5A0;
typedef struct {
    s32 use_word;
    s32 f4;
    s32 ri;
    BN_004FF5A0 RR;
    BN_004FF5A0 N;
    char _p[0x48 - 0x34];
    UL_004FF5A0 n0;
} Mont_004FF5A0;
typedef struct Cb_004FF5A0 { s32 (*callback)(struct Cb_004FF5A0 *, s32, s32); } Cb_004FF5A0;
typedef struct { s32 tos; BN_004FF5A0 bn[13]; s32 f108; Cb_004FF5A0 *progress; } Ctx_004FF5A0;
typedef struct { char _p[0x10]; Mont_004FF5A0 *mont_context; unsigned char *recipe; } P_004FF5A0;

extern void *bn_copy(BN_004FF5A0 *, BN_004FF5A0 *);
extern s32 bn_zero_extend(BN_004FF5A0 *, s32);
extern s32 bn_mod(void *, void *, s32, void *);
extern void *bn_expand(BN_004FF5A0 *, s32);
extern void bn_mul_normal(UL_004FF5A0 *, UL_004FF5A0 *, s32, UL_004FF5A0 *, s32);
extern void bn_mont_reduce_words(UL_004FF5A0 *, UL_004FF5A0 *, UL_004FF5A0 *, s32, UL_004FF5A0);
extern void bn_sqr_normal(UL_004FF5A0 *, UL_004FF5A0 *, s32, UL_004FF5A0 *);
extern void bn_fix_top(BN_004FF5A0 *);

/* Raises a to an exponent modulo the engine's modulus by following a windowed byte recipe (built
   from exponent, or the stored one), calling the progress callback if set. Returns 0 on success. */
s32 modexp_engine_exp(P_004FF5A0 *engine, BN_004FF5A0 *result, BN_004FF5A0 *a, BN_004FF5A0 *exponent, Ctx_004FF5A0 *ctx) {
    UL_004FF5A0 *table[16];
    unsigned char *recipe;
    s32 tos;
    s32 table_size;
    BN_004FF5A0 *reduced_base;
    Mont_004FF5A0 *mont;
    Cb_004FF5A0 *cb;
    s32 ticks;
    BN_004FF5A0 *N;
    s32 n;
    s32 ret;
    BN_004FF5A0 *t;
    s32 i, c, z;
    UL_004FF5A0 *d, *tmp, *acc, *np;
    UL_004FF5A0 n0;

    ret = 0;
    mont = engine->mont_context;
    N = &mont->N;
    cb = ctx->progress;
    n = mont->N.top;
    tos = ctx->tos;
    ticks = 0;

    if (a->top == n && a->d[n - 1] < N->d[n - 1]) {
        reduced_base = a;
    } else if (a->top >= n) {
        reduced_base = &ctx->bn[ctx->tos++];
        if (!bn_mod(reduced_base, a, (s32)N, ctx)) {
            goto err;
        }
    } else {
        reduced_base = &ctx->bn[ctx->tos++];
        bn_copy(reduced_base, a);
    }
    bn_zero_extend(reduced_base, n);

    if (exponent != 0) {
        if (bn_exp_recipe_select((s32 *)exponent, (s32 *)&recipe, 0, ctx) < 2) {
            goto err;
        }
        ctx->tos++;
    } else {
        if (engine->recipe == 0) {
            return 1;
        }
        recipe = engine->recipe;
    }

    table_size = recipe[3];
    recipe += 4;
    t = &ctx->bn[ctx->tos++];
    if (result->dmax < n) {
        bn_expand(result, n);
    }
    if (t->dmax < n * (table_size + 6)) {
        bn_expand(t, n * (table_size + 6));
    }
    d = t->d;
    tmp = d + n * 2;
    acc = d + n * 4;
    table[0] = d + n * 6;
    np = mont->N.d;
    n0 = mont->n0;

    bn_mul_normal(d, reduced_base->d, n, mont->RR.d, n);
    bn_mont_reduce_words(table[0], d, np, n, n0);
    if (table_size > 1) {
        bn_sqr_normal(d, table[0], n, tmp);
        bn_mont_reduce_words(tmp, d, np, n, n0);
        for (i = 1; i < table_size; i++) {
            table[i] = table[i - 1] + n;
            bn_mul_normal(d, table[i - 1], n, tmp, n);
            bn_mont_reduce_words(table[i], d, np, n, n0);
        }
    }

    c = *recipe++;
    z = *recipe++;
    libc_memcpy(acc, (s32)table[c >> 1], n * 8);
    if (z != 0) do {
        for (i = 0; i < z; i++) {
            bn_sqr_normal(d, acc, n, tmp);
            bn_mont_reduce_words(acc, d, np, n, n0);
        }
        c = *recipe++;
        z = *recipe++;
        if (c == 0 && z == 0) {
            break;
        }
        if (z != 0 || c != 1) {
            bn_mul_normal(d, acc, n, table[c >> 1], n);
            bn_mont_reduce_words(acc, d, np, n, n0);
            if (cb != 0) {
                ret = cb->callback(cb, 0xff, ticks++);
                if (ret != 0) {
                    goto err;
                }
            }
        } else {
            bn_mul_normal(d, acc, n, reduced_base->d, n);
            bn_mont_reduce_words(result->d, d, np, n, n0);
            goto done;
        }
    } while (z != 0);
    for (i = n; i < n * 2; i++) {
        acc[i] = 0;
    }
    bn_mont_reduce_words(result->d, acc, np, n, n0);
done:
    ret = 0;
    result->top = n;
    bn_fix_top(result);
err:
    if (cb != 0) {
        ret = cb->callback(cb, 0xff, -1);
        if (ret != 0) {
            goto err;
        }
    }
    ctx->tos = tos;
    return ret;
}
