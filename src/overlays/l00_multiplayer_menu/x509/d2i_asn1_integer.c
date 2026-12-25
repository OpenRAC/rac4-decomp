/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004F94F0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"


extern void *libc_memcpy(void *, const void *, unsigned int);

typedef struct Asn1String { s32 length; s32 type; u8 *data; s32 pad; s64 flags; } Asn1String;

extern Asn1String *ASN1_STRING_type_new(s32);

extern void ASN1_STRING_free(Asn1String *);

extern s32 ASN1_get_object(u8 **, long *, s32 *, s32 *, long);

extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* Decodes a DER INTEGER into *out or a new string; a negative value is stored as its magnitude
   with type 0x102. Returns it, or null after reporting an error. */
Asn1String *d2i_ASN1_INTEGER(Asn1String **out, u8 **pp, long length) {
    Asn1String *ret;
    u8 *p;
    u8 *write;
    u8 *data;
    long content_length;
    s32 header_flags;
    s32 tag;
    s32 xclass;
    s32 i;

    if (out == 0 || *out == 0) {
        if ((ret = ASN1_STRING_type_new(2)) == 0) {
            return 0;
        }
        ret->type = 2;
    } else {
        ret = *out;
    }

    p = *pp;
    header_flags = ASN1_get_object(&p, &content_length, &tag, &xclass, length);
    if (header_flags & 0x80) {
        i = 0x65;
        goto err;
    }
    if (content_length > length - (p - *pp)) {
        i = 0x65;
        goto err;
    }
    if (tag != 2) {
        i = 0x71;
        goto err;
    }

    data = crypto_malloc((s32)content_length + 1);
    if (data == 0) {
        i = 0x21;
        goto err;
    }
    write = data;
    if (*p & 0x80) {
        ret->type = 0x102;
        if (*p == 0xFF) {
            p++;
            content_length--;
        }
        for (i = content_length; i > 0; i--) {
            *write++ = ~*p++ + 1;
        }
    } else {
        ret->type = 2;
        if (*p == 0 && content_length != 1) {
            p++;
            content_length--;
        }
        libc_memcpy(data, p, content_length);
        p += content_length;
    }
    if (ret->data != 0) {
        crypto_free(ret->data);
    }
    ret->data = data;
    ret->length = content_length;
    if (out != 0) {
        *out = ret;
    }
    *pp = p;
    return ret;
err:
    ERR_put_error(0xD, 0x80, i, 0, 0);
    if (ret != 0 && (out == 0 || *out != ret)) {
        ASN1_STRING_free(ret);
    }
    return 0;
}
