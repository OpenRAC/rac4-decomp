/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004ED228. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} AS;

typedef struct {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    long slen;
    u8 *max;
    u8 *q;
    u8 **pp;
    s32 line;
} AC;

typedef struct {
    s32 pad;
    s32 version;
    s32 write_params;
    BN *p;
    BN *q;
    BN *g;
    BN *pub_key;
    BN *priv_key;
    BN *kinv;
    BN *r;
    s32 flags;
    void *method_mont_p;
} DSA;

extern void *bn_ctx_new(void);
extern void bn_init(BN *);
extern s32 func_L00_005360B8(AC *, long *);
extern void *d2i_ASN1_INTEGER(AS **, u8 **, long);
extern BN *bn_bin2bn(u8 *, s32, BN *);
extern s32 asn1_Finish(AC *);
extern void *bn_mont_ctx_new(void);
extern s32 bn_mont_ctx_set(void *, BN *, void *);
extern BN *bn_mod_inverse(BN *, BN *, BN *, void *);
extern s32 bn_mod_mul(BN *, BN *, BN *, BN *, void *);
extern s32 bn_mod_exp2_mont(BN *, BN *, BN *, BN *, BN *, BN *, void *, void *);
extern s32 bn_mod(BN *, BN *, BN *, void *);
extern s32 bn_ucmp(BN *, BN *);
extern void ASN1_STRING_free(void *);
extern void bn_free(BN *);
extern void bn_ctx_free(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Checks a DER-encoded DSA signature of a digest against the key. Returns 1 on a match and 0
   otherwise. */
s32 DSA_verify(s32 type, u8 *dgst, s32 dgst_len, u8 *sigbuf, s32 siglen, DSA *dsa) {
    long length = siglen;
    AC c;
    void *ctx;
    BN u1_value, inverse_s, sig_r, t1;
    AS *bs = 0;
    void *montgomery;
    s32 ret = 0;

    ctx = bn_ctx_new();
    if (ctx == 0) goto err;

    bn_init(&u1_value);
    bn_init(&inverse_s);
    bn_init(&sig_r);
    bn_init(&t1);

    c.p = sigbuf;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!func_L00_005360B8(&c, &length)) { c.line = 57; goto err; }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == 0) { c.line = 58; goto err; }
    c.slen -= (c.p - c.q);
    if (bn_bin2bn(bs->data, bs->length, &sig_r) == 0) goto err_bn;
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == 0) { c.line = 61; goto err; }
    c.slen -= (c.p - c.q);
    if (bn_bin2bn(bs->data, bs->length, &u1_value) == 0) goto err_bn;
    if (!asn1_Finish(&c)) goto err;

    if (dsa->method_mont_p == 0 && (dsa->flags & 1)) {
        if ((dsa->method_mont_p = bn_mont_ctx_new()) != 0)
            if (!bn_mont_ctx_set(dsa->method_mont_p, dsa->p, ctx)) goto err;
    }
    montgomery = dsa->method_mont_p;

    if (bn_mod_inverse(&inverse_s, &u1_value, dsa->q, ctx) == 0) goto err_bn;
    if (bn_bin2bn(dgst, dgst_len, &u1_value) == 0) goto err_bn;
    if (!bn_mod_mul(&u1_value, &u1_value, &inverse_s, dsa->q, ctx)) goto err_bn;
    if (!bn_mod_mul(&inverse_s, &sig_r, &inverse_s, dsa->q, ctx)) goto err_bn;
    if (!bn_mod_exp2_mont(&t1, dsa->g, &u1_value, dsa->pub_key, &inverse_s, dsa->p, ctx, montgomery)) goto err_bn;
    if (!bn_mod(&u1_value, &t1, dsa->q, ctx)) goto err_bn;
    ret = bn_ucmp(&u1_value, &sig_r) == 0;
    if (0) {
err:
        ERR_put_error(10, 0x6C, c.error, 0, 0);
    }
    if (0) {
err_bn:
        ERR_put_error(10, 0x6C, 0x803, 0, 0);
    }
    if (bs != 0) ASN1_STRING_free(bs);
    bn_free(&sig_r);
    bn_free(&u1_value);
    bn_free(&inverse_s);
    bn_free(&t1);
    if (ctx != 0) bn_ctx_free(ctx);
    return ret;
}
