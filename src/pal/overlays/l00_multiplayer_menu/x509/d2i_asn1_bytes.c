/* cflags: @ee29 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "pal/menu_encoded_data.h"
#include "pal/parser_context.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void *libc_memcpy(void *, const void *, u32);
extern void func_L00_004F89C8(s32 library, s32 function, s32 reason, const char *file, s32 line);
extern s32 func_L00_00535C18(u8 **cursor, s64 *length, s32 *tag, s32 *klass, s64 limit);
extern PalMenuEncodedData *ASN1_OCTET_STRING_new(void);
extern s32 func_L00_005461D8(PalMenuEncodedData *value, PalParserContext *state);

/* Reads the expected tag into a reusable value and commits the cursor on success. */
PalMenuEncodedData *d2i_ASN1_bytes(PalMenuEncodedData **output, u8 **input, s64 limit, s32 expectedTag, s32 expectedClass)
{
    PalParserContext state;
    u8 *cursor;
    s64 length;
    s32 parsedTag;
    s32 parsedClass;
    PalMenuEncodedData *value;
    u8 *buffer;
    s32 header;
    s32 error = 0;

    if (output == NULL || *output == NULL) {
        if ((value = ASN1_OCTET_STRING_new()) == NULL) {
            return NULL;
        }
    } else {
        value = *output;
    }
    cursor = *input;
    header = func_L00_00535C18(&cursor, &length, &parsedTag, &parsedClass, limit);
    if ((header & 0x80) || limit - (cursor - *input) < length) {
        error = 0x65;
        goto fail;
    }
    if (parsedTag != expectedTag) {
        error = 0x95;
        goto fail;
    }
    if (header & 0x20) {
        state.pp = input;
        state.p = cursor;
        state.inf = header;
        state.slen = length;
        state.tag = expectedTag;
        state.xclass = expectedClass;
        state.max = limit != 0 ? cursor + (s32)limit : NULL;
        if (!func_L00_005461D8(value, &state)) {
            goto fail;
        }
        cursor = state.p;
        goto ok;
    }
    if (length != 0) {
        if (value->length < (s64)((u64)length + 1) || value->data == NULL) {
            if (value->data != NULL) {
                crypto_free(value->data);
            }
            buffer = func_L00_004FB1D8((s32)((u32)length + 1U));
            if (buffer == NULL) {
                error = 0x21;
                goto fail;
            }
        } else {
            buffer = value->data;
        }
        libc_memcpy(buffer, cursor, (u32)length);
        buffer[length] = 0;
        cursor += length;
    } else {
        buffer = NULL;
        if (value->data != NULL) {
            crypto_free(value->data);
        }
    }
    value->length = (u32)length;
    value->data = buffer;
    value->tag = expectedTag;
ok:
    if (output != NULL) {
        *output = value;
    }
    *input = cursor;
    return value;
fail:
    if (value != NULL && (output == NULL || *output != value)) {
        ASN1_STRING_free(value);
    }
    func_L00_004F89C8(0xD, 0x7E, error, 0, 0);
    return NULL;
}
