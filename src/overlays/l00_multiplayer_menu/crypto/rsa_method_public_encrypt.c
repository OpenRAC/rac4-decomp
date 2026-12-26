/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0[8];
} Bignum;

typedef struct {
    s32 f0;
    s32 f4;
    s32 (*f8)(s32, unsigned char *, s32, s32, u32, s32);
} RsaPaddingMethod;

typedef struct {
    s32 f0;
    Bignum f4;
    u8 pad[0x48 - 0x24];
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    RsaPaddingMethod *f58;
} RsaKey;

typedef struct {
    s32 f0;
    s32 f4;
    RsaKey *f8;
} RsaContext;

typedef struct {
    u8 pad[0x10C];
    s32 f10C;
} BignumContext;

extern void func_00538180(Bignum *);
extern s32 bn_num_bits(Bignum *);
extern void bn_free(void *);
extern BignumContext *bn_ctx_new(void);
extern void bn_ctx_free(BignumContext *);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);
extern s32 BN_bn2bin(Bignum *, unsigned char *);
extern s32 bn_mod_exp_dispatch(s32, Bignum *, Bignum *, s32, s32, BignumContext *);

/* RSA mode 3: pads the input, raises it to the public exponent and writes a full-width,
   zero-filled block. Returns 0 on success. */
s32 rsa_method_public_encrypt(RsaContext *ctx, s32 command, unsigned char *out, s32 *out_len, u32 capacity, s32 input, u32 input_len, s32 options) {
    Bignum a;
    Bignum b;
    RsaKey *key;
    BignumContext *bn_ctx = NULL;
    s32 size;
    s32 i;
    s32 j;
    s32 k;
    s32 ret = 1;

    if (command != 3) {
        return 2;
    }
    func_00538180(&a);
    func_00538180(&b);
    key = ctx->f8;
    size = (bn_num_bits(&key->f4) + 7) / 8;
    if (capacity < size || size < input_len) goto end;
    ret = key->f58->f8(key->f48, out, size, input, input_len, options);
    if (ret != 0) goto end;
    if (bn_bin2bn(out, size, &a) == NULL) goto end;
    bn_ctx = bn_ctx_new();
    if (bn_ctx == NULL) {
        ret = 1;
        goto end;
    }
    bn_ctx->f10C = key->f4C;
    ret = bn_mod_exp_dispatch(key->f54, &b, &a, 0, 0, bn_ctx);
    if (ret != 0) goto end;
    i = (bn_num_bits(&b) + 7) / 8;
    j = size - i;
    BN_bn2bin(&b, out + j);
    if (size < i) goto end;
    for (k = 0; k < size - i; k++) {
        out[k] = 0;
    }
    ret = 0;
    *out_len = size;
end:
    if (bn_ctx != NULL) {
        bn_ctx_free(bn_ctx);
    }
    bn_free(&b);
    bn_free(&a);
    return ret;
}
