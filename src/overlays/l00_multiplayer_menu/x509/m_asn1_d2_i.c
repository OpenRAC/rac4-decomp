/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004F41D8). */
typedef struct Asn1ParseContext {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    s64 slen;
    u8 *max;
    u8 *q;
    u8 **pp;
    s32 line;
} Asn1ParseContext;

typedef struct {
    void *f0;
    void *f4;
} X509Validity;
extern void *d2i_ASN1_UTCTIME(void **, u8 **, s64);
extern void X509_VAL_free(X509Validity *);

/* OpenSSL M_ASN1_D2I_* d2i function */
X509Validity *M_ASN1_D2I_(X509Validity **a, u8 **pp, s64 length) {
    Asn1ParseContext c;
    X509Validity *ret = 0;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = (X509Validity *)x509_val_new()) == 0) {
            c.line = 0x29;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x2C;
        goto err;
    }
    c.q = c.p;
    if (d2i_ASN1_UTCTIME(&ret->f0, &c.p, c.slen) == 0) {
        c.line = 0x2D;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_ASN1_UTCTIME(&ret->f4, &c.p, c.slen) == 0) {
        c.line = 0x2E;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (!asn1_Finish(&c)) {
        c.line = 0x2F;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    ERR_put_error(13, 0xAF, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) {
        X509_VAL_free(ret);
    }
    return 0;
}
