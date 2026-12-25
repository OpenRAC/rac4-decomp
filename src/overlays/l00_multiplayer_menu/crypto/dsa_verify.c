/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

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
extern s32 func_L00_005360B8(void *arg0, void *arg1);
extern void *d2i_ASN1_INTEGER(void *, void *, s64);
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
extern void bn_free(void *);
extern void bn_ctx_free(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* DSA_verify: Check siglen bytes of DER signature in sigbuf against dgst of dgst_len bytes using
 * dsa. Return 1 for a match or zero on failure. Type is unused. */
s32 DSA_verify(s32 type, u8 *dgst, s32 dgst_len, u8 *sigbuf, s32 siglen, DSA *dsa) {
    long length = siglen;
    AC reader;
    void *ctx;
    BN u1_value, inverse_s, sig_r, v;
    AS *der_integer = 0;
    void *montgomery;
    s32 valid = 0;

    ctx = bn_ctx_new();
    if (ctx == 0) goto err;

    bn_init(&u1_value);
    bn_init(&inverse_s);
    bn_init(&sig_r);
    bn_init(&v);

    reader.p = sigbuf;
    reader.max = (length == 0) ? 0 : (reader.p + length);
    if (!func_L00_005360B8(&reader, &length)) { reader.line = 57; goto err; }
    reader.q = reader.p;
    if (d2i_ASN1_INTEGER(&der_integer, &reader.p, reader.slen) == 0) { reader.line = 58; goto err; }
    reader.slen -= (reader.p - reader.q);
    if (bn_bin2bn(der_integer->data, der_integer->length, &sig_r) == 0) goto err_bn;
    reader.q = reader.p;
    if (d2i_ASN1_INTEGER(&der_integer, &reader.p, reader.slen) == 0) { reader.line = 61; goto err; }
    reader.slen -= (reader.p - reader.q);
    if (bn_bin2bn(der_integer->data, der_integer->length, &u1_value) == 0) goto err_bn;
    if (!asn1_Finish(&reader)) goto err;

    if (dsa->method_mont_p == 0 && (dsa->flags & 1)) {
        if ((dsa->method_mont_p = bn_mont_ctx_new()) != 0)
            if (!bn_mont_ctx_set(dsa->method_mont_p, dsa->p, ctx)) goto err;
    }
    montgomery = dsa->method_mont_p;

    if (bn_mod_inverse(&inverse_s, &u1_value, dsa->q, ctx) == 0) goto err_bn;
    if (bn_bin2bn(dgst, dgst_len, &u1_value) == 0) goto err_bn;
    if (!bn_mod_mul(&u1_value, &u1_value, &inverse_s, dsa->q, ctx)) goto err_bn;
    if (!bn_mod_mul(&inverse_s, &sig_r, &inverse_s, dsa->q, ctx)) goto err_bn;
    if (!bn_mod_exp2_mont(&v, dsa->g, &u1_value, dsa->pub_key, &inverse_s, dsa->p, ctx, montgomery)) goto err_bn;
    if (!bn_mod(&u1_value, &v, dsa->q, ctx)) goto err_bn;
    valid = bn_ucmp(&u1_value, &sig_r) == 0;
    if (0) {
err:
        ERR_put_error(10, 0x6C, reader.error, 0, 0);
    }
    if (0) {
err_bn:
        ERR_put_error(10, 0x6C, 0x803, 0, 0);
    }
    if (der_integer != 0) ASN1_STRING_free(der_integer);
    bn_free(&sig_r);
    bn_free(&u1_value);
    bn_free(&inverse_s);
    bn_free(&v);
    if (ctx != 0) bn_ctx_free(ctx);
    return valid;
}
