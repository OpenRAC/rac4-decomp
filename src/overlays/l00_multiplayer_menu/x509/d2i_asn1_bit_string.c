/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Asn1BitString {
    s32 length;
    s32 type;
    u8 *data;
    s32 fC;
    s64 flags;
} Asn1BitString;

extern void libc_memcpy(u8 *, u8 *, s32);
extern void func_004FAD28(void *);
extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern void *crypto_malloc(unsigned int);
extern s32 ASN1_get_object(u8 **pp, s64 *len, s32 *tagOut, s32 *classOut, s64 remain);
extern void *ASN1_STRING_type_new(s32 arg0);

/* Decodes a DER BIT STRING into *out or a new string, keeping the unused-bit count in the low flag
   bits. Returns it, or null after reporting an error. */
Asn1BitString *d2i_ASN1_BIT_STRING(Asn1BitString **out, u8 **pp, s64 length) {
    Asn1BitString *ret;
    u8 *p;
    u8 *data;
    s64 content_length;
    s32 tag;
    s32 xclass;
    s32 header_flags;
    s32 reason;

    if (out == 0 || *out == 0) {
        ret = ASN1_STRING_type_new(3);
        if (ret == 0) {
            return 0;
        }
    } else {
        ret = *out;
    }
    p = *pp;
    header_flags = ASN1_get_object(&p, &content_length, &tag, &xclass, length);
    if (header_flags & 0x80) {
        reason = 0x65;
        goto err;
    }
    if (content_length > length - (p - *pp)) {
        reason = 0x65;
        goto err;
    }
    if (tag != 3) {
        reason = 0x74;
        goto err;
    }
    if (content_length < 1) {
        reason = 0x86;
        goto err;
    }
    reason = *p++;
    ret->flags &= ~0xF;
    ret->flags |= 8 | (reason & 7);
    if (content_length-- > 1) {
        data = crypto_malloc((s32)content_length);
        if (data == 0) {
            reason = 0x21;
            goto err;
        }
        libc_memcpy(data, p, (s32)content_length);
        data[(s32)content_length - 1] &= (0xFF << reason);
        p += (s32)content_length;
    } else {
        data = 0;
    }
    ret->length = (s32)content_length;
    if (ret->data != 0) {
        func_004FAD28(ret->data);
    }
    ret->data = data;
    ret->type = 3;
    if (out != 0) {
        *out = ret;
    }
    *pp = p;
    return ret;
err:
    ERR_put_error(0xD, 0x7B, reason, 0, 0);
    if (ret != 0 && (out == 0 || *out != ret)) {
        func_005362F8(ret);
    }
    return 0;
}
