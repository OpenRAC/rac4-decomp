/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0[8];
} Bignum;

typedef struct {
    s32 (*f0)(s32, unsigned char *, s32, s32, s32, s32);
} RsaPaddingMethod;

typedef struct {
    s32 f0;
    Bignum f4;
    u8 pad[0x48 - 0x24];
    s32 f48;
    u8 pad2[0x58 - 0x4C];
    RsaPaddingMethod *f58;
} RsaKey;

typedef struct {
    s32 f0;
    s32 f4;
    RsaKey *f8;
} RsaContext;

extern void func_00538180(Bignum *);
extern s32 rsa_private_transform(Bignum *, Bignum *, RsaKey *);
extern s32 bn_num_bits(Bignum *);
extern void bn_free(void *);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);
extern s32 BN_bn2bin(Bignum *, unsigned char *);

/* RSA private-key encryption: encodes the input to a full-width block (modes 1 and 10), applies
   the private transform and writes the result. */
s32 rsa_method_private_encrypt(RsaContext *ctx, s32 command, unsigned char *out, s32 *out_len, u32 capacity, s32 input, s32 input_len, s32 options) {
    Bignum a;
    Bignum b;
    RsaKey *key;
    s32 n;
    s32 j;
    s32 i;
    s32 ret = 1;

    if (command != 1 && command != 10) {
        return 2;
    }
    func_00538180(&a);
    func_00538180(&b);
    key = ctx->f8;
    n = (bn_num_bits(&key->f4) + 7) / 8;
    if (capacity < n) {
        ret = 1;
        goto end;
    }
    if (key->f58->f0(key->f48, out, n, input, input_len, options) != 0) goto end;
    bn_bin2bn(out, n, &a);
    if (rsa_private_transform(&b, &a, key) != 0) goto end;
    i = (bn_num_bits(&b) + 7) / 8;
    if (n < i) goto end;
    j = n - BN_bn2bin(&b, out + (n - i));
    for (i = 0; i < j; i++) {
        out[i] = 0;
    }
    ret = 0;
    *out_len = n;
end:
    bn_free(&b);
    bn_free(&a);
    return ret;
}
