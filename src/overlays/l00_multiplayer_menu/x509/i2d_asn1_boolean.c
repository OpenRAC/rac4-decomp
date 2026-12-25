/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void ASN1_put_object(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 ASN1_object_size(s32 arg0, s32 arg1, s32 arg2);

/* Encodes a BOOLEAN as DER (tag 1, one content byte); writes through `pp` when it is not null
   and returns the length. */
s32 i2d_ASN1_BOOLEAN(s32 value, u8 **pp) {
    u8 *p;
    s32 total_length;
    total_length = ASN1_object_size(0, 1, 1);
    if (pp == 0) {
        return total_length;
    }
    p = *pp;
    ASN1_put_object(&p, 0, 1, 1, 0);
    *(p++) = (u8)value;
    *pp = p;
    return total_length;
}
