/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct CryptoAttr { s32 group; s32 id; s32 f8; s32 data; s32 length; } CryptoAttr;
typedef struct BigNum { s32 *data; s32 len; s32 f8; s32 fC; s32 f10; } BigNum;
typedef struct DhState {
    s32 f0;
    s32 flags;
    s32 bits;
    BigNum prime;
    BigNum generator;
    BigNum public_key;
    BigNum private_key;
    s32 f5C;
    s32 f60;
    s32 montgomery;
} DhState;
typedef struct DhMethodCtx { s32 f0; s32 f4; DhState *state; } DhMethodCtx;

extern void *libc_memset(void *, s32, s32);
extern void func_00538180(BigNum *);
extern void *crypto_malloc(unsigned int);
extern s32 dh_method_cleanup(void *object);
extern s32 crypto_attrs_find(s32, s32, s32, s32 *, CryptoAttr **, s32);
extern s32 bn_num_bits(BigNum *);
extern void *bn_ctx_new(void);
extern void bn_ctx_free(u8 *object);
extern void *bn_bin2bn(s32 s, s32 len, void *ret);
extern s32 bn_method_call_default(s32, void *);
extern s32 method_select_and_call(s32, void *, s32, s32, u8 *);

/* Builds the DH method state from the parameter attributes: prime (which must be odd),
   generator, optional keys and the Montgomery context. Returns 0 on success. */
s32 dh_method_init(DhMethodCtx *ctx, s32 params) {
    CryptoAttr *attribute;
    s32 index;
    s32 ret;
    DhState *state;
    u8 *bn_ctx;

    ret = 1;
    bn_ctx = bn_ctx_new();
    if (bn_ctx == 0) {
        return 1;
    }
    state = ctx->state;
    if (state != 0) {
        dh_method_cleanup(ctx);
    }
    state = crypto_malloc(0x68);
    if (state == 0) {
        goto cleanup;
    }
    libc_memset(state, 0, 0x68);
    ctx->state = state;
    func_00538180(&state->prime);
    func_00538180(&state->generator);
    func_00538180(&state->public_key);
    func_00538180(&state->private_key);
    state->flags = 0;
    index = 0;
    crypto_attrs_find(params, 1, 2, &index, &attribute, 4);
    state->f5C = attribute ? attribute->data : 0;
    crypto_attrs_find(params, 1, 3, &index, &attribute, 4);
    state->f60 = attribute ? attribute->data : 0;
    index = 0;
    crypto_attrs_find(params, 0x12, 1, &index, &attribute, 4);
    if (attribute == 0) {
        goto cleanup;
    }
    bn_bin2bn(attribute->data, attribute->length, &state->prime);
    if (state->prime.len <= 0) {
        goto cleanup;
    }
    if ((state->prime.data[0] ^ 1) & 1) {
        goto cleanup;
    }
    crypto_attrs_find(params, 0x12, 2, &index, &attribute, 4);
    if (attribute == 0) {
        goto cleanup;
    }
    bn_bin2bn(attribute->data, attribute->length, &state->generator);
    state->flags |= 1;
    bn_method_call_default(0, &state->montgomery);
    if (method_select_and_call(state->montgomery, &state->prime, 1, 0, bn_ctx) != 0) {
        goto cleanup;
    }
    crypto_attrs_find(params, 0x12, 5, &index, &attribute, 4);
    index = bn_num_bits(&state->prime);
    if (attribute == 0) {
        state->bits = index;
    } else {
        state->bits = index < attribute->length ? index : attribute->length;
    }
    if (crypto_attrs_find(params, 0x12, 4, &index, &attribute, 4) == 0) {
        bn_bin2bn(attribute->data, attribute->length, &state->private_key);
        state->flags |= 4;
    }
    if (crypto_attrs_find(params, 0x12, 3, &index, &attribute, 4) == 0) {
        bn_bin2bn(attribute->data, attribute->length, &state->public_key);
        state->flags |= 2;
    }
    ret = 0;
cleanup:
    if (bn_ctx != 0) {
        bn_ctx_free(bn_ctx);
    }
    return ret;
}
