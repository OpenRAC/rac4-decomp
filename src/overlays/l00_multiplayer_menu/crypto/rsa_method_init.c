/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct CryptoAttribute { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } CryptoAttribute;
typedef struct T4 { u8 pad[0x1C]; s32 f1C; } T4;
typedef struct RsaContext { T4 *f0; s32 f4; u8 *f8; s32 fC; } RsaContext;

extern void *libc_memset(void *, s32, s32);
extern void func_00538180(void *);
extern void *crypto_malloc(unsigned int);
extern void rsa_method_cleanup(RsaContext *);
extern s32 crypto_attrs_find(s32, s32, s32, s32 *, CryptoAttribute **, s32);
extern s32 crypto_attrs_require(s32, s32, void *);
extern void *bn_ctx_new(void);
extern void bn_ctx_free(u8 *object);
extern void *bn_bin2bn(s32 s, s32 len, void *ret);
extern s32 bn_method_call_default(s32, void *);
extern s32 method_select_and_call(s32, void *, s32, s32, u8 *);
extern u8 D_004A1900[];
extern u8 D_004A1920[];

/* Builds the RSA method state from the key attributes: modulus, exponents and, when present, the
   CRT primes with their Montgomery contexts and blinding values. Returns 0, 1 on allocation
   failure, 2 for a missing attribute or 4 when neither key half is complete. */
s32 rsa_method_init(RsaContext *ctx, s32 attrs) {
    CryptoAttribute *record;
    s32 i;
    s32 sp8;
    s32 result;
    u8 *key;
    u8 *bn_ctx;
    s32 prime_count;
    u8 *factors;
    s32 *mont_ctxs;

    result = 1;
    sp8 = 0;
    key = ctx->f8;
    if (key != 0) {
        rsa_method_cleanup(ctx);
    }
    key = crypto_malloc(0x5C);
    if (key == 0) {
        return 1;
    }
    libc_memset(key, 0, 0x5C);
    ctx->f8 = key;
    ctx->fC &= ~5;
    i = 0;
    if (crypto_attrs_require(attrs, 0x10, D_004A1900) == 0) {
        i = 1;
        ctx->fC |= 4;
    }
    if (crypto_attrs_require(attrs, 0x10, D_004A1920) == 0) {
        i = 1;
        ctx->fC |= 1;
    }
    if (i == 0) {
        return 4;
    }
    *(s32 *)(key + 0x58) = ctx->f0->f1C;
    i = 0;
    crypto_attrs_find(attrs, 1, 2, &i, &record, 4);
    *(s32 *)(key + 0x48) = record ? record->fC : 0;
    crypto_attrs_find(attrs, 1, 3, &i, &record, 4);
    *(s32 *)(key + 0x4C) = record ? record->fC : 0;
    bn_ctx = bn_ctx_new();
    if (bn_ctx == 0) {
        goto cleanup;
    }
    *(s32 *)(bn_ctx + 0x10C) = *(s32 *)(key + 0x4C);
    if (ctx->fC & 4) {
        i = 0;
        crypto_attrs_find(attrs, 0x10, 1, &i, &record, 4);
        if (record == 0) {
            result = 2;
            goto cleanup;
        }
        prime_count = record->f10;
        *(s32 *)(key + 0x40) = prime_count;
        factors = crypto_malloc(prime_count * 0x3C);
        if (factors == 0) {
            goto cleanup;
        }
        for (i = 0; i < prime_count * 3; i++) {
            func_00538180(factors + i * 0x14);
        }
        mont_ctxs = crypto_malloc(prime_count * 4);
        if (mont_ctxs == 0) {
            goto cleanup;
        }
        *(s32 **)(key + 0x50) = mont_ctxs;
        for (i = 0; i < prime_count; i++) {
            bn_method_call_default(0, &mont_ctxs[i]);
        }
        *(u8 **)(key + 0x44) = factors;
        crypto_attrs_find(attrs, 0x10, 0x12, &i, &record, 4);
        bn_bin2bn(record->fC, record->f10, key + 0x2C);
        for (i = 0; i < prime_count; i++) {
            crypto_attrs_find(attrs, 0x10, i * 3 + 0x13, &sp8, &record, 4);
            bn_bin2bn(record->fC, record->f10, factors + i * 0x3C);
            crypto_attrs_find(attrs, 0x10, i * 3 + 0x14, &sp8, &record, 4);
            if (record == 0) {
                goto cleanup;
            }
            bn_bin2bn(record->fC, record->f10, factors + (i * 0x3C + 0x14));
            if (i != 0) {
                crypto_attrs_find(attrs, 0x10, i * 3 + 0x15, &sp8, &record, 4);
                if (record == 0) {
                    goto cleanup;
                }
                bn_bin2bn(record->fC, record->f10, factors + (i * 0x3C + 0x28));
            }
            if (method_select_and_call(mont_ctxs[i], factors + i * 0x3C, 1, 0, bn_ctx) != 0) {
                goto cleanup;
            }
            if (method_select_and_call(mont_ctxs[i], factors + (i * 0x3C + 0x14), 3, 0, bn_ctx) != 0) {
                goto cleanup;
            }
        }
    }
    i = 0;
    crypto_attrs_find(attrs, 0x10, 0x10, &i, &record, 4);
    bn_bin2bn(record->fC, record->f10, key + 4);
    if (ctx->fC & 1) {
        crypto_attrs_find(attrs, 0x10, 0x11, &i, &record, 4);
        if (record == 0) {
            goto cleanup;
        }
        bn_bin2bn(record->fC, record->f10, key + 0x18);
        bn_method_call_default(0, key + 0x54);
        if (method_select_and_call(*(s32 *)(key + 0x54), key + 4, 1, 0, bn_ctx) != 0) {
            goto cleanup;
        }
        if (method_select_and_call(*(s32 *)(key + 0x54), key + 0x18, 3, 0, bn_ctx) != 0) {
            goto cleanup;
        }
    }
    result = 0;
cleanup:
    if (bn_ctx != 0) {
        bn_ctx_free(bn_ctx);
    }
    return result;
}
