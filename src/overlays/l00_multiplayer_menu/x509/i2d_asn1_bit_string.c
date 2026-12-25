/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004F8A78 (src/levels/39_multiplayer_menu/L39_004F8A78.c, GPL-3.0), the same code in both games. */

typedef struct Asn1BitString { s32 length; s32 type; u8 *data; long flags; } Asn1BitString;
extern s32 ASN1_object_size(s32, s32, s32);
extern void ASN1_put_object(u8 **, s32, s32, s32, s32);
extern void *libc_memcpy(void *, const void *, unsigned int);
/* Encodes a BIT STRING as DER (tag 3, unused-bit count, data with the last byte masked); writes
   through `pp` when it is not null and returns the length. */
s32 i2d_ASN1_BIT_STRING(Asn1BitString *bit_string, u8 **pp) {
    s32 content_length, total_length, unused_bits, length;
    u8 *p, *data;
    if (bit_string == 0) {
        return 0;
    }
    length = bit_string->length;
    if (length > 0) {
        if (bit_string->flags & 8) {
            unused_bits = (s32)bit_string->flags & 7;
        } else {
            unused_bits = 0;
        }
    } else {
        unused_bits = 0;
    }
    content_length = 1 + length;
    total_length = ASN1_object_size(0, content_length, 3);
    if (pp == 0) {
        return total_length;
    }
    p = *pp;
    ASN1_put_object(&p, 0, content_length, 3, 0);
    *(p++) = (u8)unused_bits;
    data = bit_string->data;
    libc_memcpy(p, data, length);
    p += length;
    if (length > 0) {
        p[-1] &= (0xFF << unused_bits);
    }
    *pp = p;
    return total_length;
}
