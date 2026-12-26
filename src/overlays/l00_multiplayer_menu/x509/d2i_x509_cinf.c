/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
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
    s32 f0;
    s32 f4;
    u8 *data;
} Asn1Integer;

typedef struct {
    s32 count;
} PointerStack;

typedef struct {
    Asn1Integer *version;
    void *serial_number;
    void *signature_algorithm;
    void *issuer;
    void *validity;
    void *subject;
    void *public_key;
    void *f1C;
    void *f20;
    PointerStack *extensions;
} X509CertInfo;

extern void *func_0052FFD8(void *, Asn1ParseContext *, s64);
extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern void *sk_pop(PointerStack *);
extern X509CertInfo *X509_CINF_new(void);
extern void X509_CINF_free(void *arg0);
extern void d2i_X509_EXTENSION(void);
extern void X509_EXTENSION_free(void *object);
extern void *d2i_X509_PUBKEY(void *, Asn1ParseContext *, s64);
extern s32 d2i_ASN1_BIT_STRING(void *, Asn1ParseContext *, s64);
extern void *d2i_ASN1_INTEGER(void *, Asn1ParseContext *, s64);
extern s32 ASN1_get_object(Asn1ParseContext *, s64 *, s32 *, s32 *, s64);
extern s32 asn1_Finish(Asn1ParseContext *);
extern s32 asn1_GetSequence(Asn1ParseContext *, s64 *);
extern void asn1_add_error(u8 *, s32);
extern void *d2i_X509_NAME(void *, Asn1ParseContext *, s64);
extern void *d2i_ASN1_SET(void *, Asn1ParseContext *, s64, void *, void *, s32, s32);
extern s32 d2i_X509_ALGOR(void *, Asn1ParseContext *, s64);

/* Decodes a nested record of nine fields from a tagged byte stream. */
X509CertInfo *d2i_X509_CINF(X509CertInfo **a, u8 **pp, s64 length) {
    s32 ver = 0;
    Asn1ParseContext c;
    X509CertInfo *ret;

    c.error = 4;
    c.pp = pp;
    c.q = *pp;
    if (a != NULL && *a != NULL) {
        ret = *a;
    } else if ((ret = X509_CINF_new()) == NULL) {
        c.line = 0x3B;
        goto err;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + length;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x3E;
        goto err;
    }
    if (*c.p == 0xA0) {
        if (c.slen != 0) {
            s32 inf;
            s64 len;
            s32 tag;
            s32 xclass;
            c.q = c.p;
            inf = ASN1_get_object(&c, &len, &tag, &xclass, c.slen);
            if ((inf & 0x80) || c.slen - (c.p - c.q) < len) {
                c.error = 5;
                c.line = 0x42;
                goto err;
            }
            if (d2i_ASN1_INTEGER(ret, &c, len) == NULL) {
                c.line = 0x42;
                goto err;
            }
            c.slen -= c.p - c.q;
        }
        if (ret->version->data != NULL) {
            ver = ret->version->data[0];
        }
    } else {
        if (ret->version != NULL) {
            func_005362F8(ret->version);
            ret->version = NULL;
        }
    }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&ret->serial_number, &c, c.slen) == NULL) {
        c.line = 0x4E;
        goto err;
    }
    c.slen -= c.p - c.q;
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->signature_algorithm, &c, c.slen) == 0) {
        c.line = 0x4F;
        goto err;
    }
    c.slen -= c.p - c.q;
    c.q = c.p;
    if (d2i_X509_NAME(&ret->issuer, &c, c.slen) == NULL) {
        c.line = 0x50;
        goto err;
    }
    c.slen -= c.p - c.q;
    c.q = c.p;
    if (func_0052FFD8(&ret->validity, &c, c.slen) == NULL) {
        c.line = 0x51;
        goto err;
    }
    c.slen -= c.p - c.q;
    c.q = c.p;
    if (d2i_X509_NAME(&ret->subject, &c, c.slen) == NULL) {
        c.line = 0x52;
        goto err;
    }
    c.slen -= c.p - c.q;
    c.q = c.p;
    if (d2i_X509_PUBKEY(&ret->public_key, &c, c.slen) == NULL) {
        c.line = 0x53;
        goto err;
    }
    c.slen -= c.p - c.q;
    if (ver >= 1) {
        if (ret->f1C != NULL) {
            func_005362F8(ret->f1C);
            ret->f1C = NULL;
        }
        if (ret->f20 != NULL) {
            func_005362F8(ret->f20);
            ret->f20 = NULL;
        }
        if (c.slen != 0 && (*c.p & ~0x20) == 0x81) {
            u8 tmp = *c.p;
            *c.p = (tmp & 0xE0) | 3;
            c.q = c.p;
            if (d2i_ASN1_BIT_STRING(&ret->f1C, &c, c.slen) == 0) {
                c.line = 0x61;
                goto err;
            }
            c.slen -= c.p - c.q;
            *c.q = tmp;
        }
        if (c.slen != 0 && (*c.p & ~0x20) == 0x82) {
            u8 tmp = *c.p;
            *c.p = (tmp & 0xE0) | 3;
            c.q = c.p;
            if (d2i_ASN1_BIT_STRING(&ret->f20, &c, c.slen) == 0) {
                c.line = 0x63;
                goto err;
            }
            c.slen -= c.p - c.q;
            *c.q = tmp;
        }
    }
    if (ver >= 2) {
        if (ret->extensions != NULL && ret->extensions->count != 0) {
            do {
                X509_EXTENSION_free(sk_pop(ret->extensions));
            } while (ret->extensions->count != 0);
        }
        if (c.slen != 0 && *c.p == 0xA3) {
            s32 inf;
            s64 len;
            s32 tag;
            s32 xclass;
            c.q = c.p;
            inf = ASN1_get_object(&c, &len, &tag, &xclass, c.slen);
            if ((inf & 0x80) || c.slen - (c.p - c.q) < len) {
                c.error = 5;
                c.line = 0x6C;
                goto err;
            }
            if (d2i_ASN1_SET(&ret->extensions, &c, len, d2i_X509_EXTENSION, X509_EXTENSION_free, 0x10, 0) == NULL) {
                c.line = 0x6C;
                goto err;
            }
            c.slen -= c.p - c.q;
        }
    }
    if (!asn1_Finish(&c)) {
        c.line = 0x6E;
        goto err;
    }
    *pp = c.p;
    if (a != NULL) *a = ret;
    return ret;
err:
    ERR_put_error(0xD, 0xA2, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (ret != NULL && (a == NULL || *a != ret)) X509_CINF_free(ret);
    return NULL;
}
