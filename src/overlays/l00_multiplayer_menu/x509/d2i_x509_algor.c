/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 *cursor;
    s32 eos;
    s32 f8;
    s32 header_flags;
    s32 f10;
    s32 f14;
    s64 remaining;
    u8 *end;
    u8 *mark;
    u8 **input;
    s32 error_line;
} Asn1ParseContext;

extern void func_00542440(s32);
extern void ERR_put_error(int, int, int, int, int);
extern s32 d2i_asn1_object(void *, u8 **, s64);
extern s32 asn1_Finish(void *object);
extern s32 asn1_GetSequence(void *arg0, void *arg1);
extern void asn1_add_error(s32 arg0, s32 arg1);
extern s32 d2i_ASN1_TYPE(void *, u8 **, s64);
extern void ASN1_TYPE_free(s32);
extern s32 *X509_ALGOR_new(void);
extern s32 asn1_check_infinite_end(void *, s64);

/* Decodes an algorithm identifier from the input, allocating it when needed, with an optional
   parameter. Returns it, or null after recording an error. */
s32 *d2i_X509_ALGOR(s32 **out, u8 **cursor, s64 length) {
    Asn1ParseContext c;
    s32 *ret;

    c.input = cursor;
    c.mark = *cursor;
    c.f8 = 4;
    if (out != 0 && *out != 0) {
        ret = *out;
    } else {
        if ((ret = X509_ALGOR_new()) == 0) {
            c.error_line = 0x2C;
            goto err;
        }
    }
    c.cursor = *cursor;
    c.end = (length == 0) ? 0 : c.cursor + length;
    if (!asn1_GetSequence(&c, &length)) {
        c.error_line = 0x2F;
        goto err;
    }
    c.mark = c.cursor;
    if (!d2i_asn1_object(ret, &c.cursor, c.remaining)) {
        c.error_line = 0x30;
        goto err;
    }
    c.remaining -= c.cursor - c.mark;
    if (!((c.header_flags & 1) == 0 ? (c.remaining <= 0) : (c.eos = asn1_check_infinite_end(&c, c.remaining)))) {
        c.mark = c.cursor;
        if (!d2i_ASN1_TYPE(ret + 1, &c.cursor, c.remaining)) {
            c.error_line = 0x32;
            goto err;
        }
        c.remaining -= c.cursor - c.mark;
    } else {
        ASN1_TYPE_free(ret[1]);
        ret[1] = 0;
    }
    if (!asn1_Finish(&c)) {
        c.error_line = 0x38;
        goto err;
    }
    *cursor = c.cursor;
    if (out != 0) *out = ret;
    return ret;
err:
    ERR_put_error(0xD, 0xA0, c.f8, 0, 0);
    asn1_add_error((s32)*cursor, c.mark - *cursor);
    if (ret != 0 && (out == 0 || *out != ret)) func_00542440((s32)ret);
    return 0;
}
