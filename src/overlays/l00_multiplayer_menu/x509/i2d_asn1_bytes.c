/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 i2d_ASN1_BIT_STRING(void *a, u8 **pp);
extern void ASN1_put_object(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 ASN1_object_size(s32 arg0, s32 arg1, s32 arg2);

typedef struct {
    s32 length;
    s32 f4;
    u8 *data;
} Asn1String;

/* Computes the encoded size and optionally writes the tagged payload to the cursor. */
s32 i2d_ASN1_bytes(Asn1String *string, u8 **out, s32 tag, s32 tag_class) {
    u8 *cursor;
    s32 length;
    s32 size;

    if (string == NULL) {
        return 0;
    }
    if (tag == 3) {
        return i2d_ASN1_BIT_STRING(string, out);
    }
    length = string->length;
    size = ASN1_object_size(0, length, tag);
    if (out == NULL) {
        return size;
    }
    cursor = *out;
    ASN1_put_object(&cursor, (u32)(tag - 0x10) < 2, length, tag, tag_class);
    libc_memcpy(cursor, string->data, string->length);
    *out = (cursor += string->length);
    return size;
}
