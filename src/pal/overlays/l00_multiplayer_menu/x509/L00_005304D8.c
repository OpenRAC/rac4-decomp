/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "pal/parser_context.h"
#include "names/pal/levels.h"

extern void func_L00_004F89C8(int, int, int, int, int);
extern void *func_L00_00530690(void);
extern void func_L00_00530710(void *);
extern s32 func_L00_00536538(PalParserContext *);
extern s32 func_L00_005365B8(PalParserContext *, s64 *);
extern void func_L00_00536848(u8 *, s32);
extern void *d2i_ASN1_UTCTIME(void *, u8 **, s64);
extern void *d2i_ASN1_UTCTIME(void *, u8 **, s64);

void *func_L00_005304D8(void **a, u8 **pp, s64 length) {
    PalParserContext c;
    void **ret;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a != NULL && *a != NULL) {
        ret = *a;
    } else if ((ret = func_L00_00530690()) == NULL) {
        c.line = 0x29;
        goto err;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + length;
    if (!func_L00_005365B8(&c, &length)) {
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
    if (!func_L00_00536538(&c)) {
        c.line = 0x2F;
        goto err;
    }
    *pp = c.p;
    if (a != NULL) *a = ret;
    return ret;
err:
    func_L00_004F89C8(0xD, 175, c.error, 0, 0);
    func_L00_00536848(*pp, c.q - *pp);
    if (ret != NULL && (a == NULL || *a != ret)) func_L00_00530710(ret);
    return NULL;
}
