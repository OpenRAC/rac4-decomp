/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s32 i2d_ASN1_OCTET_STRING_pal(s32, void *);
extern void ASN1_put_object_pal(void *, s32, s32, s32, s32);
extern s32 ASN1_object_size(s32, s32, s32);
extern s32 i2d_X509_ALGOR(s32, void *);
/* Encodes a signature-style record (algorithm and digest OCTET STRING) as a DER SEQUENCE; writes
   through `pp` when it is not null and returns the length. */
s32 i2d_X509_SIG(s32 *sig, s32 *pp) {
    s32 cursor;
    s32 algorithm_length;
    s32 content_length;
    s32 result;
    if (sig == 0) return 0;
    algorithm_length = i2d_X509_ALGOR(sig[0], 0);
    content_length = algorithm_length + i2d_ASN1_OCTET_STRING_pal(sig[1], 0);
    result = ASN1_object_size(1, content_length, 0x10);
    if (pp == 0) return result;
    cursor = *pp;
    ASN1_put_object_pal(&cursor, 1, content_length, 0x10, 0);
    i2d_X509_ALGOR(sig[0], &cursor);
    i2d_ASN1_OCTET_STRING_pal(sig[1], &cursor);
    *pp = cursor;
    return result;
}
