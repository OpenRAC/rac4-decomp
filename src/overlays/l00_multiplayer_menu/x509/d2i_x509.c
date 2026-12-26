/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/parser_context.h"
#include "names/levels.h"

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
} X509Cert;

extern void *X509_new(void);
extern void X509_free(s32 *);
extern s32 asn1_Finish(PalParserContext *);
extern s32 asn1_GetSequence(PalParserContext *, s64 *);
extern void asn1_add_error(u8 *, s32);
extern void *d2i_X509_CINF(X509CertInfo **, u8 **, s64);
extern void *d2i_X509_ALGOR(s32 **, u8 **, s64);
extern void *d2i_ASN1_BIT_STRING(EncodedBits **, u8 **, s64);
extern void *X509_NAME_oneline(void *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void crypto_free(void *);

/* Decodes a four-part encoded record from the input, advancing it; returns the record, or NULL
 * after reporting the error line. */
X509Cert *d2i_x509(X509Cert **result, u8 **input, s64 length)
{
    PalParserContext context;
    X509Cert *record;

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
    ERR_put_error(0xD, 0x9F, context.error, 0, 0);
    asn1_add_error(*input, context.q - *input);
    if (record != NULL && (result == NULL || *result != record)) {
        X509_free((s32 *)record);
    }
    return NULL;
}
