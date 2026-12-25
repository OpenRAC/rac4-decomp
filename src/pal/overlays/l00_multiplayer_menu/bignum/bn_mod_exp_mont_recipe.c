/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004FECA0. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct BN {
    unsigned long *d;
    s32 top;
    s32 max;
    s32 neg;
    s32 flags;
} BN;

typedef struct CTX_004FE728 {
    s32 tos;
    BN bn[1];
} CTX_004FE728;

typedef struct MONT {
    s32 f0;
    s32 f4;
    s32 f8;
    BN rr;
} MONT;

extern s32 func_L00_00538508(BN *, unsigned long);
extern MONT *bn_mont_ctx_new(void);
extern s32 bn_mont_ctx_set(MONT *, BN *, CTX_004FE728 *);
extern s32 bn_mod(BN *, BN *, BN *, CTX_004FE728 *);
extern void BN_MONT_CTX_free(MONT *);
typedef struct { s32 tos; BN bn[13]; s32 flags; } CTX_004FECA0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    BN RR;
    BN N;
    char _p[0x48 - 0x34];
    unsigned long n0;
} Mont;

extern BN *bn_copy(BN *, BN *);
extern s32 bn_exp_recipe_select(BN *, unsigned char **, s32, CTX_004FECA0 *);
extern void func_L00_00538098(BN *, s32);
extern BN *bn_expand(BN *, s32);
extern void func_L00_00538F08(unsigned long *, unsigned long *, s32, unsigned long *, s32);
extern void bn_mont_reduce_words(unsigned long *, unsigned long *, unsigned long *, s32, unsigned long);
extern void bn_sqr_normal(unsigned long *, unsigned long *, s32, unsigned long *);
extern void *memcpy(void *, void *, s32);
extern void bn_fix_top(BN *);

/* Computes a^exponent mod modulus with Montgomery multiplication, following a byte recipe of window
   multiplies and squarings derived from the exponent and using a table of odd powers. Stops
   early if the context's 0x4000 flag is set; returns 1 on success. */
s32 bn_mod_exp_mont_recipe(BN *result, BN *base, BN *exponent, BN *modulus, CTX_004FECA0 *ctx, Mont *given_mont) {
    s32 ret = 0;
    unsigned char *recipe = 0;
    s32 tos;
    s32 table_size;
    BN *A, *B, *C, *D;
    BN *reduced_base;
    Mont *mont;
    unsigned long *table[16];
    unsigned long *Cd, *Dd, *Bd, *Nd, *RRd;
    unsigned long n0;
    s32 word_count, w, v, n, i, j;

    if (!(modulus->d[0] & 1)) {
        return 0;
    }
    tos = ctx->tos;
    if (base->top == 0 || (base->top == 1 && base->d[0] == 0)) {
        func_L00_00538508(result, 0);
        return 1;
    }
    if (exponent->top == 0 || (exponent->top == 1 && exponent->d[0] == 0)) {
        func_L00_00538508(result, 1);
        return 1;
    }
    if (exponent->top == 1 && exponent->d[0] == 1) {
        bn_copy(result, base);
        return 1;
    }

    if (given_mont != 0) {
        mont = given_mont;
    } else {
        mont = (Mont *)bn_mont_ctx_new();
        if (mont == 0) {
            goto err;
        }
        if (!bn_mont_ctx_set((MONT *)mont, modulus, (CTX_004FE728 *)ctx)) {
            goto err;
        }
    }

    bn_exp_recipe_select(exponent, &recipe, 0, ctx);
    ctx->tos++;
    table_size = recipe[3];
    w = recipe[2];
    i = (w + 127) / w;
    recipe += 4;
    word_count = mont->N.top;
    if (base->top == word_count && base->d[word_count - 1] < modulus->d[word_count - 1]) {
        reduced_base = base;
    } else if (base->top < word_count) {
        reduced_base = &ctx->bn[ctx->tos++];
        reduced_base->top = base->top;
        func_L00_00538098(reduced_base, word_count);
        for (j = 0; j < base->top; j++) {
            reduced_base->d[j] = base->d[j];
        }
    } else {
        reduced_base = &ctx->bn[ctx->tos++];
        if (!bn_mod(reduced_base, base, modulus, (CTX_004FE728 *)ctx)) {
            goto err;
        }
        func_L00_00538098(reduced_base, word_count);
    }

    j = table_size * word_count + (exponent->top * i + 5) / 4;
    A = &ctx->bn[ctx->tos++];
    B = &ctx->bn[ctx->tos++];
    C = &ctx->bn[ctx->tos++];
    D = &ctx->bn[ctx->tos++];
    if (result->max < word_count) bn_expand(result, word_count);
    if (B->max < word_count * 4) bn_expand(B, word_count * 4);
    if (C->max < word_count * 2) bn_expand(C, word_count * 2);
    if (A->max < j) bn_expand(A, j);
    if (D->max < word_count * 2) bn_expand(D, word_count * 2);

    n0 = mont->n0;
    Nd = mont->N.d;
    RRd = mont->RR.d;
    table[0] = A->d;
    Dd = D->d;
    Bd = B->d;
    Cd = C->d;
    func_L00_00538F08(Dd, reduced_base->d, word_count, RRd, word_count);
    bn_mont_reduce_words(table[0], Dd, Nd, word_count, n0);
    if (table_size >= 2) {
        bn_sqr_normal(Dd, table[0], word_count, Bd);
        bn_mont_reduce_words(Bd, Dd, Nd, word_count, n0);
        for (i = 1; i < table_size; i++) {
            table[i] = table[i - 1] + word_count;
            func_L00_00538F08(Dd, table[i - 1], word_count, Bd, word_count);
            bn_mont_reduce_words(table[i], Dd, Nd, word_count, n0);
        }
    }
    v = *recipe++;
    n = *recipe++;
    memcpy(Cd, table[v >> 1], word_count * 8);
    while (n != 0) {
        for (i = 0; i < n; i++) {
            bn_sqr_normal(Dd, Cd, word_count, Bd);
            bn_mont_reduce_words(Cd, Dd, Nd, word_count, n0);
        }
        v = *recipe++;
        n = *recipe++;
        if (v == 0 && n == 0) {
            break;
        }
        if (n != 0 || v != 1) {
            func_L00_00538F08(Dd, Cd, word_count, table[v >> 1], word_count);
            bn_mont_reduce_words(Cd, Dd, Nd, word_count, n0);
            if (ctx->flags & 0x4000) {
                goto err;
            }
        } else {
            func_L00_00538F08(Dd, Cd, word_count, reduced_base->d, word_count);
            bn_mont_reduce_words(result->d, Dd, Nd, word_count, n0);
            goto done;
        }
    }
    for (i = word_count; i < word_count * 2; i++) {
        Cd[i] = 0;
    }
    bn_mont_reduce_words(result->d, Cd, Nd, word_count, n0);
done:
    result->top = word_count;
    ret = 1;
    bn_fix_top(result);
err:
    if (given_mont == 0 && mont != 0) {
        BN_MONT_CTX_free((MONT *)mont);
    }
    ctx->tos = tos;
    return ret;
}
