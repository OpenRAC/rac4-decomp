/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void bn_ctx_free(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN;
typedef struct {
    u8 pad[0x110];
} CTX;
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} AI;
typedef struct {
    u8 pad0[0x10];
    BN *q;
    u8 pad14[0x1C - 0x14];
    BN *priv_key;
    BN *kinv;
    BN *r;
} DSA;
extern s32 bn_ctx_init(void *);
extern void bn_init(BN *);
extern s32 bn_num_bits(BN *);
extern s32 dsa_method_sign_setup(DSA *, CTX *, BN **, BN **);
extern BN *bn_bin2bn(u8 *, s32, BN *);
extern s32 bn_mod_mul(BN *, BN *, BN *, BN *, CTX *);
extern s32 BN_add(BN *, BN *, BN *);
extern s32 bn_cmp(void *, void *);
extern s32 bn_sub(BN *, BN *, BN *);
extern s32 func_L00_005386D0(BN *, u8 *);
extern s32 i2d_ASN1_INTEGER(AI *, u8 **);
extern void ASN1_put_object(void *, s32, s32, s32, s32);
extern void bn_clear_free(void *);

/* DSA_sign: Sign dlen bytes at dgst using dsa and encode both signature integers in sig. Set
 * siglen and return 1 on success or zero on failure. Type is unused. */
s32 func_L00_0052A470(s32 type, u8 *dgst, s32 dlen, u8 *sig, u32 *siglen, DSA *dsa) {
    CTX ctx;
    BN message;
    BN product;
    BN s;
    u8 rbuf[64];
    u8 sbuf[64];
    AI r_integer;
    AI s_integer;
    BN *kinv;
    BN *r;
    u8 *cursor;
    s32 size, ok = 0, reason = 0x803;
    long length;

    r = 0;
    kinv = 0;
    bn_ctx_init(&ctx);
    bn_init(&message);
    bn_init(&product);
    bn_init(&s);

    size = (bn_num_bits(dsa->q) + 7) / 8;
    if (dlen > size || dlen > 52) {
        reason = 100;
        goto err;
    }

    if (dsa->kinv == 0 || dsa->r == 0) {
        if (!dsa_method_sign_setup(dsa, &ctx, &kinv, &r)) {
            goto err;
        }
    } else {
        kinv = dsa->kinv;
        dsa->kinv = 0;
        r = dsa->r;
        dsa->r = 0;
    }

    if (bn_bin2bn(dgst, dlen, &message) == 0) goto err;
    if (!bn_mod_mul(&product, dsa->priv_key, r, dsa->q, &ctx)) goto err;
    if (!BN_add(&s, &product, &message)) goto err;
    if (bn_cmp(&s, dsa->q) > 0) {
        bn_sub(&s, &s, dsa->q);
    }
    if (!bn_mod_mul(&s, &s, kinv, dsa->q, &ctx)) goto err;

    r_integer.data = rbuf;
    r_integer.type = 2;
    r_integer.length = func_L00_005386D0(r, r_integer.data);
    s_integer.data = sbuf;
    s_integer.type = 2;
    s_integer.length = func_L00_005386D0(&s, s_integer.data);

    length = i2d_ASN1_INTEGER(&r_integer, 0);
    length += i2d_ASN1_INTEGER(&s_integer, 0);

    cursor = sig;
    ASN1_put_object(&cursor, 1, length, 16, 0);
    i2d_ASN1_INTEGER(&r_integer, &cursor);
    i2d_ASN1_INTEGER(&s_integer, &cursor);
    *siglen = cursor - sig;
    ok = 1;
    goto done;
err:
    ERR_put_error(10, 0x69, reason, 0, 0);
done:
    bn_ctx_free(&ctx);
    if (kinv != 0) bn_clear_free(kinv);
    if (r != 0) bn_clear_free(r);
    bn_clear_free(&message);
    bn_clear_free(&product);
    bn_clear_free(&s);
    return ok;
}
