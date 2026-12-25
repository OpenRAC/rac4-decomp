/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004FE728). */
typedef struct Type2 {
    unsigned long *d;
    s32 top;
    s32 max;
    s32 neg;
    s32 flags;
} Type2;

typedef struct Type3 {
    s32 tos;
    Type2 bn[1];
} Type3;

typedef struct Type4 {
    s32 f0;
    s32 f4;
    s32 f8;
    Type2 rr;
} Type4;

extern s32 bn_num_bits(Type2 *);
extern s32 func_L00_00538508(Type2 *, unsigned long);
extern Type4 *bn_mont_ctx_new(void);
extern s32 bn_mont_ctx_set(Type4 *, Type2 *, Type3 *);
extern void bn_init(Type2 *);
extern s32 bn_ucmp(Type2 *, Type2 *);
extern s32 bn_mod(Type2 *, Type2 *, Type2 *, Type3 *);
extern s32 BN_mod_mul_montgomery(Type2 *, Type2 *, Type2 *, Type4 *, Type3 *);
extern Type2 *func_L00_00546E60(void);
extern s32 BN_is_bit_set(Type2 *, s32);
extern s32 func_L00_005472D0(Type2 *, Type2 *, Type4 *, Type3 *);
extern void BN_MONT_CTX_free(Type4 *);
extern void bn_clear_free(Type2 *);

/* Computes base1^exponent1 * base2^exponent2 mod modulus in Montgomery form using a 2-bit window table for both bases,
   building a Montgomery context if none is given. Requires an odd modulus; returns 1 on success.
   From OpenSSL 0.9.x crypto/bn/bn_exp2.c, BN_mod_exp2_mont. */
s32 bn_mod_exp2_mont(Type2 *result, Type2 *base1, Type2 *exponent1, Type2 *base2, Type2 *exponent2, Type2 *modulus, Type3 *ctx, Type4 *given_mont) {
    s32 i, j, k, bits, bits1, bits2, ret = 0, wstart, wend, window, xvalue, yvalue;
    s32 start = 1, table_size = 0, x, y, size;
    Type2 *d, *aa1, *aa2, *r;
    Type2 table[4][4];
    Type4 *mont = 0;

    if (!(modulus->d[0] & 1)) {
        return 0;
    }
    d = &ctx->bn[ctx->tos++];
    r = &ctx->bn[ctx->tos++];
    bits1 = bn_num_bits(exponent1);
    bits2 = bn_num_bits(exponent2);
    if (bits1 == 0 && bits2 == 0) {
        func_L00_00538508(r, 1);
        return 1;
    }
    bits = (bits1 > bits2) ? bits1 : bits2;

    if (given_mont != 0) {
        mont = given_mont;
    } else {
        if ((mont = bn_mont_ctx_new()) == 0) goto err;
        if (!bn_mont_ctx_set(mont, modulus, ctx)) goto err;
    }

    bn_init(&table[0][0]);
    bn_init(&table[1][1]);
    bn_init(&table[0][1]);
    bn_init(&table[1][0]);
    table_size = 1;
    if (bn_ucmp(base1, modulus) >= 0) {
        bn_mod(&table[1][0], base1, modulus, ctx);
        aa1 = &table[1][0];
    } else {
        aa1 = base1;
    }
    if (bn_ucmp(base2, modulus) >= 0) {
        bn_mod(&table[0][1], base2, modulus, ctx);
        aa2 = &table[0][1];
    } else {
        aa2 = base2;
    }
    if (!BN_mod_mul_montgomery(&table[1][0], aa1, &mont->rr, mont, ctx)) goto err;
    if (!BN_mod_mul_montgomery(&table[0][1], aa2, &mont->rr, mont, ctx)) goto err;
    if (!BN_mod_mul_montgomery(&table[1][1], &table[1][0], &table[0][1], mont, ctx)) goto err;

    size = 4;
    for (x = 0; x < size; x++) {
        if (x >= 2) {
            bn_init(&table[x][0]);
            bn_init(&table[x][1]);
            if (!BN_mod_mul_montgomery(&table[x][0], &table[1][0], &table[x - 1][0], mont, ctx)) goto err;
            if (!BN_mod_mul_montgomery(&table[x][1], &table[1][0], &table[x - 1][1], mont, ctx)) goto err;
        }
        for (y = 2; y < size; y++) {
            bn_init(&table[x][y]);
            if (!BN_mod_mul_montgomery(&table[x][y], &table[x][y - 1], &table[0][1], mont, ctx)) goto err;
        }
    }
    table_size = size;

    start = 1;
    wstart = bits - 1;
    wend = 0;
    if (!BN_mod_mul_montgomery(r, func_L00_00546E60(), &mont->rr, mont, ctx)) goto err;

    for (;;) {
        xvalue = BN_is_bit_set(exponent1, wstart);
        yvalue = BN_is_bit_set(exponent2, wstart);
        if (!(xvalue || yvalue)) {
            if (!start) {
                if (!BN_mod_mul_montgomery(r, r, r, mont, ctx)) goto err;
            }
            wstart--;
            if (wstart < 0) break;
            continue;
        }

        j = wstart;
        wend = 0;
        for (i = 1; i < 2; i++) {
            if (wstart - i < 0) break;
            xvalue += xvalue;
            xvalue |= BN_is_bit_set(exponent1, wstart - i);
            yvalue += yvalue;
            yvalue |= BN_is_bit_set(exponent2, wstart - i);
        }

        if (!start) {
            for (j = 0; j < i; j++) {
                if (!BN_mod_mul_montgomery(r, r, r, mont, ctx)) goto err;
            }
        }

        if (xvalue || yvalue) {
            if (!BN_mod_mul_montgomery(r, r, &table[xvalue][yvalue], mont, ctx)) goto err;
        }

        wstart -= i;
        start = 0;
        if (wstart < 0) break;
    }
    func_L00_005472D0(result, r, mont, ctx);
    ret = 1;
err:
    if (given_mont == 0 && mont != 0) BN_MONT_CTX_free(mont);
    ctx->tos -= 2;
    for (i = 0; i < table_size; i++) {
        for (j = 0; j < table_size; j++) {
            bn_clear_free(&table[i][j]);
        }
    }
    return ret;
}
