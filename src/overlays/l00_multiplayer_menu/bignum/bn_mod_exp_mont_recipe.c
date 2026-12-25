/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004FECA0 (src/levels/39_multiplayer_menu/L39_004FE1C8.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 D_L39_0046EA54 __attribute__((section(".data")));

typedef struct S_004FE328 {
    s32 f0;
    s32 f4;
    s32 (*f8)(struct S_004FE328 *);
} S_004FE328;

typedef struct E_004FE328 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} E_004FE328;

typedef struct S_004FE6B0 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_004FE6B0;

typedef struct BN_004FE728 {
    unsigned long *d;
    s32 top;
    s32 max;
    s32 neg;
    s32 flags;
} BN_004FE728;

typedef struct CTX_004FE728 {
    s32 tos;
    BN_004FE728 bn[1];
} CTX_004FE728;

typedef struct MONT_004FE728 {
    s32 f0;
    s32 f4;
    s32 f8;
    BN_004FE728 rr;
} MONT_004FE728;

extern s32 func_L00_00538508(BN_004FE728 *, unsigned long);

extern MONT_004FE728 *bn_mont_ctx_new(void);

extern s32 bn_mont_ctx_set(MONT_004FE728 *, BN_004FE728 *, CTX_004FE728 *);

extern s32 bn_mod(BN_004FE728 *, BN_004FE728 *, BN_004FE728 *, CTX_004FE728 *);

extern void BN_MONT_CTX_free(MONT_004FE728 *);

typedef struct { s32 tos; BN_004FE728 bn[13]; s32 flags; } CTX_004FECA0;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    BN_004FE728 RR;
    BN_004FE728 N;
    char _p[0x48 - 0x34];
    unsigned long n0;
} Mont_004FECA0;
extern BN_004FE728 *bn_copy(BN_004FE728 *, BN_004FE728 *);
extern s32 bn_exp_recipe_select(BN_004FE728 *, unsigned char **, s32, CTX_004FECA0 *);
extern void func_L00_00538098(BN_004FE728 *, s32);
extern BN_004FE728 *bn_expand(BN_004FE728 *, s32);
extern void func_L00_00538F08(unsigned long *, unsigned long *, s32, unsigned long *, s32);
extern void bn_mont_reduce_words(unsigned long *, unsigned long *, unsigned long *, s32, unsigned long);
extern void bn_sqr_normal(unsigned long *, unsigned long *, s32, unsigned long *);
extern void *libc_memcpy(void *, void *, s32);
extern void bn_fix_top(BN_004FE728 *);

/* Computes a^exponent mod modulus with Montgomery multiplication, following a byte recipe of window
   multiplies and squarings derived from the exponent and using a table of odd powers. Stops
   early if the context's 0x4000 flag is set; returns 1 on success. */
s32 bn_mod_exp_mont_recipe(BN_004FE728 *result, BN_004FE728 *base, BN_004FE728 *exponent, BN_004FE728 *modulus, CTX_004FECA0 *ctx, Mont_004FECA0 *given_mont) {
    s32 ret = 0;
    unsigned char *recipe = 0;
    s32 tos;
    s32 table_size;
    BN_004FE728 *A, *B, *C, *D;
    BN_004FE728 *reduced_base;
    Mont_004FECA0 *mont;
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
        mont = (Mont_004FECA0 *)bn_mont_ctx_new();
        if (mont == 0) {
            goto err;
        }
        if (!bn_mont_ctx_set((MONT_004FE728 *)mont, modulus, (CTX_004FE728 *)ctx)) {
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
    libc_memcpy(Cd, table[v >> 1], word_count * 8);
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
        BN_MONT_CTX_free((MONT_004FE728 *)mont);
    }
    ctx->tos = tos;
    return ret;
}
