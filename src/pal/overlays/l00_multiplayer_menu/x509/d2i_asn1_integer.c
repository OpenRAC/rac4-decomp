/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_encoded_data.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004F94F0. */
extern PalMenuEncodedData *ASN1_STRING_type_new(s32 tag);
extern s32 ASN1_get_object(u8 **, s64 *, s32 *, s32 *, s64);
extern void *libc_memcpy(void *, const void *, u32);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

/* Decodes a DER INTEGER into *a or a new string; a negative value is stored as its magnitude
   with type 0x102. Returns it, or null after reporting an error. */
PalMenuEncodedData *func_L00_00535800(PalMenuEncodedData **output, u8 **input, s64 limit)
{
    PalMenuEncodedData *value;
    u8 *cursor, *out, *data;
    s64 length;
    s32 header, tag, klass, i;

    if (output == NULL || *output == NULL) {
        if ((value = ASN1_STRING_type_new(2)) == NULL) {
            return NULL;
        }
        value->tag = 2;
    } else {
        value = *output;
    }
    cursor = *input;
    header = ASN1_get_object(&cursor, &length, &tag, &klass, limit);
    if (header & 0x80) {
        i = 0x65;
        goto fail;
    }
    if (length > limit - (cursor - *input)) {
        i = 0x65;
        goto fail;
    }
    if (tag != 2) {
        i = 0x71;
        goto fail;
    }
    data = func_L00_004FB1D8((s32)length + 1);
    if (data == NULL) {
        i = 0x21;
        goto fail;
    }
    out = data;
    if (*cursor & 0x80) {
        value->tag = 0x102;
        if (*cursor == 0xFF) {
            cursor++;
            length--;
        }
        for (i = length; i > 0; i--) {
            *out++ = ~*cursor++ + 1;
        }
    } else {
        value->tag = 2;
        if (*cursor == 0 && length != 1) {
            cursor++;
            length--;
        }
        libc_memcpy(data, cursor, length);
        cursor += length;
    }
    if (value->data != NULL) {
        crypto_free(value->data);
    }
    value->data = data;
    value->length = length;
    if (output != NULL) {
        *output = value;
    }
    *input = cursor;
    return value;

fail:
    func_L00_004F89C8(0xD, 0x80, i, NULL, 0);
    if (value != NULL && (output == NULL || *output != value)) {
        ASN1_STRING_free(value);
    }
    return NULL;
}
