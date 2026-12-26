/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "pal/parser_context.h"
#include "names/pal/levels.h"

extern void ERR_put_error_pal(int, int, int, int, int);
extern void *x509_val_new(void);
extern void X509_VAL_free(void *);
extern s32 asn1_Finish_pal(PalParserContext *);
extern s32 asn1_GetSequence_pal(PalParserContext *, s64 *);
extern void asn1_add_error_pal(u8 *, s32);
extern void *d2i_ASN1_UTCTIME(void *, u8 **, s64);
extern void *d2i_ASN1_UTCTIME(void *, u8 **, s64);

void *M_ASN1_D2I_(void **a, u8 **pp, s64 length) {
    PalParserContext c;
    void **ret;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a != NULL && *a != NULL) {
        ret = *a;
    } else if ((ret = x509_val_new()) == NULL) {
        c.line = 0x29;
        goto err;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + length;
    if (!asn1_GetSequence_pal(&c, &length)) {
        c.line = 0x2C;
        goto err;
    }
    c.q = c.p;
    if (d2i_ASN1_UTCTIME(ret, &c.p, c.slen) == NULL) {
        c.line = 0x2D;
        goto err;
    }
    c.slen -= c.p - c.q;
    c.q = c.p;
    if (d2i_ASN1_UTCTIME(ret + 1, &c.p, c.slen) == NULL) {
        c.line = 0x2E;
        goto err;
    }
    c.slen -= c.p - c.q;
    if (!asn1_Finish_pal(&c)) {
        c.line = 0x2F;
        goto err;
    }
    *pp = c.p;
    if (a != NULL) *a = ret;
    return ret;
err:
    ERR_put_error_pal(0xD, 175, c.error, 0, 0);
    asn1_add_error_pal(*pp, c.q - *pp);
    if (ret != NULL && (a == NULL || *a != ret)) X509_VAL_free(ret);
    return NULL;
}
