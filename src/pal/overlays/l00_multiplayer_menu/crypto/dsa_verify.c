/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004ED228. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u32 *words;
    s32 word_count;
    s32 dmax;
    s32 neg;
    s32 flags;
} Bignum;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} Asn1String;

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
} Asn1Context;

typedef struct {
    s32 pad;
    s32 version;
    s32 write_params;
    Bignum *p;
    Bignum *q;
    Bignum *g;
    Bignum *pub_key;
    Bignum *priv_key;
    Bignum *kinv;
    Bignum *r;
    s32 flags;
    void *method_mont_p;
} DsaKey;

extern void *bn_ctx_new(void);
extern void bn_init(Bignum *);
extern s32 asn1_GetSequence(Asn1Context *, long *);
extern void *d2i_ASN1_INTEGER_ntsc(Asn1String **, u8 **, long);
extern Bignum *bn_bin2bn(u8 *, s32, Bignum *);
extern s32 asn1_Finish(Asn1Context *);
extern void *bn_mont_ctx_new(void);
extern s32 bn_mont_ctx_set(void *, Bignum *, void *);
extern Bignum *bn_mod_inverse(Bignum *, Bignum *, Bignum *, void *);
extern s32 bn_mod_mul(Bignum *, Bignum *, Bignum *, Bignum *, void *);
extern s32 bn_mod_exp2_mont(Bignum *, Bignum *, Bignum *, Bignum *, Bignum *, Bignum *, void *, void *);
extern s32 bn_mod(Bignum *, Bignum *, Bignum *, void *);
extern s32 bn_ucmp_ntsc(Bignum *, Bignum *);
extern void ASN1_STRING_free(void *);
extern void bn_free(Bignum *);
extern void bn_ctx_free(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Checks a DER-encoded DSA signature of a digest against the key. Returns 1 on a match and 0
   otherwise. */
s32 DSA_verify(s32 type, u8 *dgst, s32 dgst_len, u8 *sigbuf, s32 siglen, DsaKey *dsa) {
    long length = siglen;
    Asn1Context c;
    void *ctx;
    Bignum u1_value, inverse_s, sig_r, t1;
    Asn1String *bs = 0;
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
    if (!asn1_GetSequence(&c, &length)) { c.line = 57; goto err; }
    c.q = c.p;
    if (d2i_ASN1_INTEGER_ntsc(&bs, &c.p, c.slen) == 0) { c.line = 58; goto err; }
    c.slen -= (c.p - c.q);
    if (bn_bin2bn(bs->data, bs->length, &sig_r) == 0) goto err_bn;
    c.q = c.p;
    if (d2i_ASN1_INTEGER_ntsc(&bs, &c.p, c.slen) == 0) { c.line = 61; goto err; }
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
    ret = bn_ucmp_ntsc(&u1_value, &sig_r) == 0;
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
