/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    union { u8 *p; s32 w; } p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    union { s64 l; s16 h; } slen;
    u8 *max;
    union { u8 *p; s32 w; } q;
    u8 **pp;
    s32 line;
} Asn1ParseContext;

typedef struct X509Extension {
    void *f0;
    s16 critical;
    s16 f6;
    void *value;
    s32 fC;
    s64 f10;
    u8 *f18;
    void (*f1C)(struct X509Extension *);
} X509Extension;

extern void ERR_put_error(int, int, int, int, int);
extern X509Extension *X509_EXTENSION_new(void);
extern void X509_EXTENSION_free(void *object);
extern s32 d2i_ASN1_BOOLEAN(s32 *, Asn1ParseContext *, s64);
extern s32 d2i_asn1_object(void *, Asn1ParseContext *, s64);
extern s32 asn1_Finish(void *object);
extern s32 asn1_GetSequence(Asn1ParseContext *arg0, s64 *arg1);
extern void asn1_add_error(u8 *arg0, s32 arg1);
extern s32 *d2i_ASN1_OCTET_STRING(void *, Asn1ParseContext *, s64);

/* Decodes a record of an identifier, an optional flag and a value from a tagged byte stream. */
X509Extension *d2i_X509_EXTENSION(X509Extension **a, u8 **pp, s64 length) {
    Asn1ParseContext c;
    X509Extension *ret;

    c.error = 4;
    c.pp = pp;
    c.q.p = *pp;
    if (a != NULL && *a != NULL) {
        ret = *a;
    } else if ((ret = X509_EXTENSION_new()) == NULL) {
        c.line = 0x38;
        goto err;
    }
    c.p.p = *pp;
    c.max = (length == 0) ? 0 : c.p.p + length;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x3B;
        goto err;
    }
    c.q.p = c.p.p;
    if (d2i_asn1_object(ret, &c, c.slen.l) == 0) {
        c.line = 0x3C;
        goto err;
    }
    c.slen.l -= c.p.p - c.q.p;
    if (ret->f18 != 0 && ret->f1C != NULL) {
        ret->f1C(ret);
    }
    ret->f10 = 0;
    ret->f18 = 0;
    ret->f6 = 0;
    if (c.slen.l != 0 && *c.p.p == 1) {
        s32 i;
        c.q.p = c.p.p;
        if (d2i_ASN1_BOOLEAN(&i, &c, c.slen.l) < 0) {
            goto err;
        }
        ret->critical = i;
        c.slen.l -= c.p.p - c.q.p;
        if (ret->critical == 0) {
            ret->f6 = 1;
        }
    }
    c.q.p = c.p.p;
    if (d2i_ASN1_OCTET_STRING(&ret->value, &c, c.slen.l) == 0) {
        c.line = 0x4C;
        goto err;
    }
    c.slen.l -= c.p.p - c.q.p;
    if (!asn1_Finish(&c)) {
        c.line = 0x4E;
        goto err;
    }
    *pp = c.p.p;
    if (a != NULL) *a = ret;
    return ret;
err:
    ERR_put_error(0xD, 0xA5, c.error, 0, 0);
    asn1_add_error(*pp, c.q.p - *pp);
    if (ret != NULL && (a == NULL || *a != ret)) X509_EXTENSION_free(ret);
    return NULL;
}
