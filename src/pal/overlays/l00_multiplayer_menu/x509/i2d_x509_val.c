/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s32 i2d_ASN1_UTCTIME(s32, void *);
extern void ASN1_put_object_pal(void *, s32, s32, s32, s32);
extern s32 ASN1_object_size(s32, s32, s32);
extern s32 i2d_ASN1_UTCTIME(s32, void *);
/* Encodes a validity record (two UTCTime values, not before and not after) as a DER SEQUENCE;
   writes through `pp` when it is not null and returns the length. */
s32 i2d_X509_VAL(s32 *validity, s32 *pp) {
    s32 cursor;
    s32 not_before_length;
    s32 content_length;
    s32 result;
    if (validity == 0) return 0;
    not_before_length = i2d_ASN1_UTCTIME(validity[0], 0);
    content_length = not_before_length + i2d_ASN1_UTCTIME(validity[1], 0);
    result = ASN1_object_size(1, content_length, 0x10);
    if (pp == 0) return result;
    cursor = *pp;
    ASN1_put_object_pal(&cursor, 1, content_length, 0x10, 0);
    i2d_ASN1_UTCTIME(validity[0], &cursor);
    i2d_ASN1_UTCTIME(validity[1], &cursor);
    *pp = cursor;
    return result;
}
