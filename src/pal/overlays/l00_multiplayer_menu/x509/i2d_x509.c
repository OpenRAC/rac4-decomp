/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/parser_context.h"
#include "pal/l00_hash_table.h"
#include "names/pal/levels.h"

typedef struct Type1 EncodedBits;
typedef struct {
    u8 pad00[0x14];
    void *subject;
} X509CertInfo;

typedef struct {
    void *f00;
    X509CertInfo *cert_info;
    s32 *signature_algorithm;
    EncodedBits *signature;
    u8 pad10[8];
    void *subject_line;
} X509Certificate;

extern void *X509_new(void);
extern void X509_free(s32 *);
extern s32 asn1_Finish(PalParserContext *);
extern s32 asn1_GetSequence(PalParserContext *, s64 *);
extern void asn1_add_error(u8 *, s32);
extern void *d2i_X509_CINF(X509CertInfo **, u8 **, s64);
extern void *d2i_X509_ALGOR(s32 **, u8 **, s64);
extern void *d2i_ASN1_BIT_STRING(EncodedBits **, u8 **, s64);
extern void *X509_NAME_oneline(void *, s32, s32);
extern void ERR_put_error_pal(s32, s32, s32, s32, s32);

extern s32 func_L00_0052E950(s32 *, u8 **);
extern s32 func_L00_00542110(s32 *, s32 *);
extern s32 func_L00_00534888(EncodedBits *, u8 **);
extern s32 func_L00_00535FB0(s32, s32, s32);
extern void ASN1_put_object(u8 **, s32, s32, s32, s32);

/* Encodes a certificate (to-be-signed part, signature algorithm, signature) as a DER SEQUENCE;
   writes through `output` when it is not null and returns the length. */
s32 i2d_X509(X509Certificate *certificate, u8 **output)
{
    u8 *cursor;
    s32 length;
    s32 result;

    if (certificate == NULL) {
        return 0;
    }
    length = func_L00_0052E950((s32 *)certificate->cert_info, NULL);
    length += func_L00_00542110(certificate->signature_algorithm, NULL);
    length += func_L00_00534888(certificate->signature, NULL);
    result = func_L00_00535FB0(1, length, 0x10);
    if (output == NULL) {
        return result;
    }
    cursor = *output;
    ASN1_put_object(&cursor, 1, length, 0x10, 0);
    func_L00_0052E950((s32 *)certificate->cert_info, &cursor);
    func_L00_00542110(certificate->signature_algorithm, (s32 *)&cursor);
    func_L00_00534888(certificate->signature, &cursor);
    *output = cursor;
    return result;
}

X509Certificate *d2i_x509(X509Certificate **result, u8 **input, s64 length)
{
    PalParserContext context;
    X509Certificate *record;

    context.pp = input;
    context.q = *input;
    context.error = 4;
    if (result != NULL && *result != NULL) {
        record = *result;
    } else if ((record = X509_new()) == NULL) {
        context.line = 0x3D;
        goto error;
    }
    context.p = *input;
    context.max = length == 0 ? NULL : context.p + length;
    if (!asn1_GetSequence(&context, &length)) {
        context.line = 0x40;
        goto error;
    }
    context.q = context.p;
    if (d2i_X509_CINF(&record->cert_info, &context.p, context.slen) == NULL) {
        context.line = 0x41;
        goto error;
    }
    context.slen -= context.p - context.q;
    context.q = context.p;
    if (d2i_X509_ALGOR(&record->signature_algorithm, &context.p, context.slen) == NULL) {
        context.line = 0x42;
        goto error;
    }
    context.slen -= context.p - context.q;
    context.q = context.p;
    if (d2i_ASN1_BIT_STRING(&record->signature, &context.p, context.slen) == NULL) {
        context.line = 0x43;
        goto error;
    }
    context.slen -= context.p - context.q;
    if (record->subject_line != NULL) {
        crypto_free(record->subject_line);
    }
    record->subject_line = X509_NAME_oneline(record->cert_info->subject, 0, 0);
    if (!asn1_Finish(&context)) {
        context.line = 0x48;
        goto error;
    }
    *input = context.p;
    if (result != NULL) {
        *result = record;
    }
    return record;

error:
    ERR_put_error_pal(0xD, 0x9F, context.error, 0, 0);
    asn1_add_error(*input, context.q - *input);
    if (record != NULL && (result == NULL || *result != record)) {
        X509_free((s32 *)record);
    }
    return NULL;
}
