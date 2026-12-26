/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E3B68 (src/levels/39_multiplayer_menu/L39_004E3B68.c, GPL-3.0), the same code in both games. */

typedef struct Bignum {
    s32 f[8];
} Bignum;
typedef struct RsaPaddingMethod {
    s32 _p0[3];
    s32 (*fC)(s32, s32 *, s32, s32, s32, s32);
} RsaPaddingMethod;
typedef struct RsaKey {
    s32 f0;
    s32 f4[21];
    RsaPaddingMethod *f58;
} RsaKey;
typedef struct RsaContext {
    s32 _p0[2];
    RsaKey *f8;
} RsaContext;
extern void bn_init(Bignum *);
extern void bn_free(Bignum *);
extern s32 bn_num_bits(s32 *);
extern void bn_bin2bn(s32, u32, Bignum *);
extern s32 rsa_private_transform(Bignum *, Bignum *, RsaKey *);
extern s32 BN_bn2bin(Bignum *, s32);
/* RSA mode 2: private-decrypts the input, then has the method's padding hook decode it into out.
   Returns 0 on success, 2 for a wrong command or 3 if the input is longer than the modulus. */
s32 rsa_method_private_decrypt(RsaContext *ctx, s32 command, s32 out, u32 *out_len, u32 capacity, s32 input, u32 input_len, s32 options) {
    Bignum a;
    Bignum b;
    u32 size;
    RsaKey *key;
    s32 ret;
    s32 r;
    ret = 1;
    if (command != 2) {
        return 2;
    }
    bn_init(&a);
    bn_init(&b);
    key = ctx->f8;
    size = (bn_num_bits(key->f4) + 7) / 8;
    if (capacity >= size) {
        if (size < input_len) {
            ret = 3;
        } else {
            bn_bin2bn(input, input_len, &a);
            if (rsa_private_transform(&b, &a, key) == 0) {
                r = BN_bn2bin(&b, out);
                if (key->f58->fC(out, (s32 *)&size, out, r, size, options) == 0) {
                    ret = 0;
                    *out_len = size;
                }
            }
        }
    }
    bn_free(&b);
    bn_free(&a);
    return ret;
}
