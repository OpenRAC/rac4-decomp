/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void ASN1_put_object(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 ASN1_object_size(s32, s32, s32);

/* Encodes an INTEGER as DER, adding a 0x00 or 0xFF pad byte when needed and negating a negative
   magnitude (type 0x102); writes through `pp` when not null and returns the length. */
s32 i2d_ASN1_INTEGER(s32 *integer, u8 **pp) {
    s32 pad_count = 0;
    s32 content_length;
    s32 total_length;
    s32 byte_value;
    s32 type;
    u8 *p;
    u8 *n;
    u8 *start;
    u8 pad_byte = 0;

    if (integer == NULL || (u8 *)integer[2] == NULL) {
        return 0;
    }
    type = integer[1];
    if (integer[0] == 0) {
        content_length = 1;
    } else {
        content_length = integer[0];
        byte_value = *(u8 *)integer[2];
        if (type == 2 && byte_value > 127) {
            pad_count = 1;
            pad_byte = 0;
        } else if (type == 0x102 && byte_value > 128) {
            pad_count = 1;
            pad_byte = 0xFF;
        }
        content_length += pad_count;
    }
    total_length = ASN1_object_size(0, content_length, 2);
    if (pp == NULL) {
        return total_length;
    }
    p = *pp;
    ASN1_put_object(&p, 0, content_length, 2, 0);
    if (pad_count) {
        *(p++) = pad_byte;
    }
    if (integer[0] == 0) {
        *(p++) = 0;
    } else if (type == 2) {
        libc_memcpy(p, (u8 *)integer[2], integer[0]);
        p += integer[0];
    } else {
        n = (u8 *)integer[2];
        start = p;
        for (byte_value = integer[0]; byte_value > 0; byte_value--) {
            *(p++) = ~*(n++) + 1;
        }
        if (!pad_count) {
            *start |= 0x80;
        }
    }
    *pp = p;
    return total_length;
}
