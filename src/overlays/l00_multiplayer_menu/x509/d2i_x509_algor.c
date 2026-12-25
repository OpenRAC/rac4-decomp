/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s64 f18;
    u8 *f20;
    u8 *f24;
    u8 **f28;
    s32 f2C;
} Type1;

extern void func_00542440(s32);
extern void ERR_put_error(int, int, int, int, int);
extern s32 func_L00_00535680(void *, u8 **, s64);
extern s32 asn1_Finish(void *object);
extern s32 func_L00_005360B8(void *arg0, void *arg1);
extern void asn1_add_error(s32 arg0, s32 arg1);
extern s32 d2i_ASN1_TYPE(void *, u8 **, s64);
extern void ASN1_TYPE_free(s32);
extern s32 *func_L00_005423D8(void);
extern s32 asn1_check_infinite_end(void *, s64);

/* Decodes an algorithm identifier from the input, allocating it when needed, with an optional
   parameter. Returns it, or null after recording an error. */
s32 *d2i_X509_ALGOR(s32 **out, u8 **cursor, s64 length) {
    Type1 c;
    s32 *ret;

    c.f28 = cursor;
    c.f24 = *cursor;
    c.f8 = 4;
    if (out != 0 && *out != 0) {
        ret = *out;
    } else {
        if ((ret = func_L00_005423D8()) == 0) {
            c.f2C = 0x2C;
            goto err;
        }
    }
    c.f0 = *cursor;
    c.f20 = (length == 0) ? 0 : c.f0 + length;
    if (!func_L00_005360B8(&c, &length)) {
        c.f2C = 0x2F;
        goto err;
    }
    c.f24 = c.f0;
    if (!func_L00_00535680(ret, &c.f0, c.f18)) {
        c.f2C = 0x30;
        goto err;
    }
    c.f18 -= c.f0 - c.f24;
    if (!((c.fC & 1) == 0 ? (c.f18 <= 0) : (c.f4 = asn1_check_infinite_end(&c, c.f18)))) {
        c.f24 = c.f0;
        if (!d2i_ASN1_TYPE(ret + 1, &c.f0, c.f18)) {
            c.f2C = 0x32;
            goto err;
        }
        c.f18 -= c.f0 - c.f24;
    } else {
        ASN1_TYPE_free(ret[1]);
        ret[1] = 0;
    }
    if (!asn1_Finish(&c)) {
        c.f2C = 0x38;
        goto err;
    }
    *cursor = c.f0;
    if (out != 0) *out = ret;
    return ret;
err:
    ERR_put_error(0xD, 0xA0, c.f8, 0, 0);
    asn1_add_error((s32)*cursor, c.f24 - *cursor);
    if (ret != 0 && (out == 0 || *out != ret)) func_00542440((s32)ret);
    return 0;
}
