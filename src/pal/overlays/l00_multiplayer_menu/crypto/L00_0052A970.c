/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004EE670. */
#include "common.h"
#include "names/pal/levels.h"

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

extern void func_L00_00538220(CTX *);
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
extern void ASN1_put_object(u8 **, s32, s32, s32, s32);
extern void bn_ctx_free(void *);
extern void bn_clear_free(void *);

s32 func_L00_0052A970(s32 type, u8 *dgst, s32 dlen, u8 *sig, u32 *siglen, DSA *dsa) {
    CTX ctx;
    BN m;
    BN xr;
    BN s;
    u8 rbuf[64];
    u8 sbuf[64];
    AI rbs;
    AI sbs;
    BN *kinv;
    BN *r;
    u8 *p;
    s32 i, ret = 0, reason = 0x803;
    long len;

    r = 0;
    kinv = 0;
    func_L00_00538220(&ctx);
    bn_init(&m);
    bn_init(&xr);
    bn_init(&s);

    i = (bn_num_bits(dsa->q) + 7) / 8;
    if (dlen > i || dlen > 52) {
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

    if (bn_bin2bn(dgst, dlen, &m) == 0) goto err;
    if (!bn_mod_mul(&xr, dsa->priv_key, r, dsa->q, &ctx)) goto err;
    if (!BN_add(&s, &xr, &m)) goto err;
    if (bn_cmp(&s, dsa->q) > 0) {
        bn_sub(&s, &s, dsa->q);
    }
    if (!bn_mod_mul(&s, &s, kinv, dsa->q, &ctx)) goto err;

    rbs.data = rbuf;
    rbs.type = 2;
    rbs.length = func_L00_005386D0(r, rbs.data);
    sbs.data = sbuf;
    sbs.type = 2;
    sbs.length = func_L00_005386D0(&s, sbs.data);

    len = i2d_ASN1_INTEGER(&rbs, 0);
    len += i2d_ASN1_INTEGER(&sbs, 0);

    p = sig;
    ASN1_put_object(&p, 1, len, 16, 0);
    i2d_ASN1_INTEGER(&rbs, &p);
    i2d_ASN1_INTEGER(&sbs, &p);
    *siglen = p - sig;
    ret = 1;
    goto done;
err:
    ERR_put_error(10, 0x69, reason, 0, 0);
done:
    bn_ctx_free(&ctx);
    if (kinv != 0) bn_clear_free(kinv);
    if (r != 0) bn_clear_free(r);
    bn_clear_free(&m);
    bn_clear_free(&xr);
    bn_clear_free(&s);
    return ret;
}
