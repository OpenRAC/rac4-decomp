/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 i2d_ASN1_OBJECT(s32, void *);
extern void ASN1_put_object(void *, s32, s32, s32, s32);
extern s32 ASN1_object_size(s32, s32, s32);
extern s32 func_L00_00536E60(s32, void *);
/* Encodes an algorithm identifier (object and optional parameter) as a DER sequence. Returns the
   size; writes only when an output cursor is given. */
s32 i2d_X509_ALGOR(s32 *algorithm, s32 *out) {
    s32 cursor;
    s32 content_length;
    s32 total_length;
    if (algorithm == 0) return 0;
    content_length = i2d_ASN1_OBJECT(algorithm[0], 0);
    if (algorithm[1] != 0) content_length += func_L00_00536E60(algorithm[1], 0);
    total_length = ASN1_object_size(1, content_length, 0x10);
    if (out == 0) return total_length;
    cursor = *out;
    ASN1_put_object(&cursor, 1, content_length, 0x10, 0);
    i2d_ASN1_OBJECT(algorithm[0], &cursor);
    if (algorithm[1] != 0) func_L00_00536E60(algorithm[1], &cursor);
    *out = cursor;
    return total_length;
}
