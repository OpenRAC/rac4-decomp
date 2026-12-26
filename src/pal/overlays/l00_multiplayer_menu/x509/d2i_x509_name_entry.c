/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_0050A710. */
#include "pal/parser_context.h"
#include "names/pal/levels.h"

typedef struct PalMenuSharedObject PalMenuSharedObject;
typedef struct PalEncodedValue PalEncodedValue;

typedef struct {
    s32 word00;
    PalMenuSharedObject *object;
    PalEncodedValue *value;
    s32 set;
} PalNameEntry;

extern PalNameEntry *X509_NAME_ENTRY_new(void);
extern s32 asn1_GetSequence(PalParserContext *, s64 *);
extern PalMenuSharedObject *d2i_asn1_object(PalMenuSharedObject **, u8 **, s64);
extern PalEncodedValue *d2i_ASN1_text_string(PalEncodedValue **, u8 **, s64);
extern s32 asn1_Finish(PalParserContext *);
extern void asn1_add_error(u8 *, s32);
extern void X509_NAME_ENTRY_free(PalNameEntry *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Decodes a name entry (object identifier and text value) from the input, allocating it when
   needed. Returns it, or null after recording an error. */
PalNameEntry *d2i_X509_NAME_ENTRY(PalNameEntry **destination, u8 **input, s64 length)
{
    PalParserContext context;
    PalNameEntry *entry = NULL;

    context.pp = input;
    context.q = *input;
    context.error = 4;
    if (destination == NULL || *destination == NULL) {
        entry = X509_NAME_ENTRY_new();
        if (entry == NULL) {
            context.line = 0x3E;
            goto error;
        }
    } else {
        entry = *destination;
    }
    context.p = *input;
    context.max = (length == 0) ? NULL : context.p + length;
    if (!asn1_GetSequence(&context, &length)) {
        context.line = 0x41;
        goto error;
    }
    context.q = context.p;
    if (d2i_asn1_object(&entry->object, &context.p, context.slen) == NULL) {
        context.line = 0x42;
        goto error;
    }
    context.slen -= context.p - context.q;
    context.q = context.p;
    if (d2i_ASN1_text_string(&entry->value, &context.p, context.slen) == NULL) {
        context.line = 0x43;
        goto error;
    }
    context.slen -= context.p - context.q;
    entry->set = 0;
    if (!asn1_Finish(&context)) {
        context.line = 0x45;
        goto error;
    }
    *input = context.p;
    if (destination != NULL) {
        *destination = entry;
    }
    return entry;

error:
    ERR_put_error(13, 0xA8, context.error, 0, 0);
    asn1_add_error(*input, context.q - *input);
    if (entry != NULL && (destination == NULL || *destination != entry)) {
        X509_NAME_ENTRY_free(entry);
    }
    return NULL;
}
