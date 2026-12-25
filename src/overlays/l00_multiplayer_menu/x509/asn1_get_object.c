/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 asn1_get_length(u8 **, s32 *, s32, s32);

/* Reads a DER identifier and length from *pp, storing length, tag and class. Returns the
   constructed bit ORed with the indefinite flag, or 0x80 on error. */
s32 ASN1_get_object(u8 **pp, s32 length_out, s32 *tagOut, s32 *classOut, long bytes_left) {
    u8 *p;
    s32 indefinite;
    s32 constructed;
    s32 tag_class;
    s32 low_tag;
    s32 tag;
    long long_tag;

    p = *pp;
    if (bytes_left == 0) goto fail;
    constructed = *p & 0x20;
    tag_class = *p & 0xC0;
    low_tag = *p & 0x1F;
    if (low_tag == 0x1F) {
        p++;
        if (--bytes_left == 0) goto fail;
        long_tag = 0;
        while (*p & 0x80) {
            long_tag <<= 7;
            long_tag |= *(p++) & 0x7F;
            if (--bytes_left == 0) goto fail;
        }
        long_tag <<= 7;
        long_tag |= *(p++) & 0x7F;
        tag = (s32)long_tag;
    } else {
        tag = low_tag;
        p++;
        if (--bytes_left == 0) goto fail;
    }
    *tagOut = tag;
    *classOut = tag_class;
    if (!asn1_get_length(&p, &indefinite, length_out, (s32)bytes_left)) goto fail;
    *pp = p;
    return constructed | indefinite;
fail:
    ERR_put_error(0xD, 0x6B, 0x78, 0, 0);
    return 0x80;
}
