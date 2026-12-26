/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_encoded_data.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_00509EA0. */
extern PalMenuEncodedData *ASN1_OCTET_STRING_new(void);
extern s32 ASN1_get_object(u8 **, s64 *, s32 *, s32 *, s64);
extern PalMenuEncodedData *d2i_ASN1_BIT_STRING_pal(PalMenuEncodedData **, u8 **, s64);
extern void *libc_memcpy(void *, const void *, u32);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);
extern u64 asn1_tag_type_masks[];

/* Decodes a string of one of the types allowed by the bit mask (a bit string goes to its own
   decoder) into a new or given object. Returns null after recording an error. */
PalMenuEncodedData *d2i_ASN1_type_bytes(PalMenuEncodedData **output, u8 **input, s64 limit, u64 allowed)
{
    PalMenuEncodedData *value = NULL;
    u8 *cursor, *buffer;
    s64 length;
    s32 header, tag, klass;
    s32 error = 0;

    cursor = *input;
    header = ASN1_get_object(&cursor, &length, &tag, &klass, limit);
    if (header & 0x80) {
        error = 0x65;
        goto fail;
    }
    if (length > limit - (cursor - *input)) {
        error = 0x65;
        goto fail;
    }
    if (tag >= 32) {
        error = 0x87;
        goto fail;
    }
    if (!(allowed & asn1_tag_type_masks[tag])) {
        error = 0x96;
        goto fail;
    }
    if (tag == 3) {
        return d2i_ASN1_BIT_STRING_pal(output, input, limit);
    }
    if (output == NULL || *output == NULL) {
        if ((value = ASN1_OCTET_STRING_new()) == NULL) {
            return NULL;
        }
    } else {
        value = *output;
    }
    if (length != 0) {
        buffer = crypto_malloc((s32)length + 1);
        if (buffer == NULL) {
            error = 0x21;
            goto fail;
        }
        libc_memcpy(buffer, cursor, (u32)length);
        buffer[length] = 0;
        cursor += length;
    } else {
        buffer = NULL;
    }
    if (value->data != NULL) {
        crypto_free(value->data);
    }
    value->length = (u32)length;
    value->data = buffer;
    value->tag = tag;
    if (output != NULL) {
        *output = value;
    }
    *input = cursor;
    return value;

fail:
    ERR_put_error_pal(0xD, 0x86, error, NULL, 0);
    if (value != NULL && (output == NULL || *output != value)) {
        ASN1_STRING_free(value);
    }
    return NULL;
}
