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
} Type1;

extern void ERR_put_error(int, int, int, int, int);
extern void *func_L00_0052FE48(void);
extern void X509_SIG_free(void *);
extern s32 asn1_Finish(Type1 *);
extern s32 func_L00_005360B8(Type1 *, s64 *);
extern void asn1_add_error(u8 *, s32);
extern void *d2i_ASN1_OCTET_STRING(void *, u8 **, s64);
extern void *d2i_X509_ALGOR(void *, u8 **, s64);

/* Decodes a DER record of algorithm and digest OCTET STRING into *out or a new object. Returns the
   object, or null after reporting an error. */
void *d2i_X509_SIG(void **out, u8 **pp, s64 length) {
    Type1 c;
    void **sig;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (out != NULL && *out != NULL) {
        sig = *out;
    } else if ((sig = func_L00_0052FE48()) == NULL) {
        c.line = 0x29;
        goto err;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + length;
    if (!func_L00_005360B8(&c, &length)) {
        c.line = 0x2C;
        goto err;
    }
    c.q = c.p;
    if (d2i_X509_ALGOR(sig, &c.p, c.slen) == NULL) {
        c.line = 0x2D;
        goto err;
    }
    c.slen -= c.p - c.q;
    c.q = c.p;
    if (d2i_ASN1_OCTET_STRING(sig + 1, &c.p, c.slen) == NULL) {
        c.line = 0x2E;
        goto err;
    }
    c.slen -= c.p - c.q;
    if (!asn1_Finish(&c)) {
        c.line = 0x2F;
        goto err;
    }
    *pp = c.p;
    if (out != NULL) *out = sig;
    return sig;
err:
    ERR_put_error(0xD, 0xAE, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (sig != NULL && (out == NULL || *out != sig)) X509_SIG_free(sig);
    return NULL;
}
