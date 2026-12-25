/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 i2d_X509_PUBKEY(s32 *object, s32 *arg1);
extern s32 i2d_ASN1_BIT_STRING(void *a, u8 **pp);
extern s32 i2d_ASN1_INTEGER(s32, u8 **);
extern void ASN1_put_object(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 ASN1_object_size(s32, s32, s32);
extern s32 i2d_X509_NAME(s32, u8 **);
extern s32 i2d_ASN1_SET(void *list, s32 *out, s32 (*fn)(s32, void *), s32 arg3, s32 arg4);
extern s32 i2d_X509_ALGOR(s32 *object, s32 *arg1);
extern s32 func_0052FF10(s32, u8 **);
extern s32 i2d_X509_EXTENSION(s32, void *);

/* Encodes a certificate's to-be-signed part as a DER SEQUENCE (version, serial, algorithm,
   issuer, validity, subject, public key, optional unique ids and extensions). Writes through pp
   and advances it, or only measures when pp is null; returns the encoded length. */
s32 i2d_X509_CINF(s32 *cinf, u8 **out_pp) {
    s32 total_length;
    s32 extensions_length = 0;
    s32 version_length = 0;
    s32 content_length = 0;
    u8 *cursor;
    u8 *tag_start;

    if (cinf == NULL) {
        return 0;
    }
    if (cinf[0] != 0) {
        version_length = i2d_ASN1_INTEGER(cinf[0], NULL);
        content_length = ASN1_object_size(1, version_length, 0);
    }
    content_length += i2d_ASN1_INTEGER(cinf[1], NULL);
    content_length += i2d_X509_ALGOR((s32 *)cinf[2], NULL);
    content_length += i2d_X509_NAME(cinf[3], NULL);
    content_length += func_0052FF10(cinf[4], NULL);
    content_length += i2d_X509_NAME(cinf[5], NULL);
    content_length += i2d_X509_PUBKEY((s32 *)cinf[6], NULL);
    if (cinf[7] != 0) {
        content_length += i2d_ASN1_BIT_STRING((void *)cinf[7], NULL);
    }
    if (cinf[8] != 0) {
        content_length += i2d_ASN1_BIT_STRING((void *)cinf[8], NULL);
    }
    if (cinf[9] != 0 && *(s32 *)cinf[9] != 0) {
        extensions_length = i2d_ASN1_SET((void *)cinf[9], NULL, i2d_X509_EXTENSION, 0x10, 0);
        content_length += ASN1_object_size(1, extensions_length, 3);
    }
    total_length = ASN1_object_size(1, content_length, 0x10);
    if (out_pp == NULL) {
        return total_length;
    }
    {
        cursor = *out_pp;
        ASN1_put_object(&cursor, 1, content_length, 0x10, 0);
        if (cinf[0] != 0) {
            ASN1_put_object(&cursor, 1, version_length, 0, 0x80);
            i2d_ASN1_INTEGER(cinf[0], &cursor);
        }
        i2d_ASN1_INTEGER(cinf[1], &cursor);
        i2d_X509_ALGOR((s32 *)cinf[2], (s32 *)&cursor);
        i2d_X509_NAME(cinf[3], &cursor);
        func_0052FF10(cinf[4], &cursor);
        i2d_X509_NAME(cinf[5], &cursor);
        i2d_X509_PUBKEY((s32 *)cinf[6], (s32 *)&cursor);
        if (cinf[7] != 0) {
            tag_start = cursor;
            i2d_ASN1_BIT_STRING((void *)cinf[7], &cursor);
            tag_start[0] = (tag_start[0] & 0x20) | 0x81;
        }
        if (cinf[8] != 0) {
            tag_start = cursor;
            i2d_ASN1_BIT_STRING((void *)cinf[8], &cursor);
            tag_start[0] = (tag_start[0] & 0x20) | 0x82;
        }
        if (cinf[9] != 0 && *(s32 *)cinf[9] != 0) {
            ASN1_put_object(&cursor, 1, extensions_length, 3, 0x80);
            i2d_ASN1_SET((void *)cinf[9], (s32 *)&cursor, i2d_X509_EXTENSION, 0x10, 0);
        }
        *out_pp = cursor;
    }
    return total_length;
}
