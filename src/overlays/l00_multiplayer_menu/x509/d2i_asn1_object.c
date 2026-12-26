/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    void *f00;
    void *f04;
    s32 references;
    s32 length;
    u8 *data;
    u32 flags;
} Asn1Object;

extern u8 *crypto_malloc(s32);
extern void crypto_free(void *);
extern void *libc_memcpy(void *, const void *, u32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *ASN1_OBJECT_new(void);
extern void asn1_object_free(Asn1Object *);
extern s32 ASN1_get_object(u8 **input, s64 *lenOut, s32 *tagOut, s32 *classOut, s64 remaining);

/* Parses a DER object identifier into a new or reused object. */
Asn1Object *d2i_asn1_object(Asn1Object **result, u8 **input, s64 remaining)
{
    Asn1Object *object;
    Asn1Object *existing;
    u8 *data;
    u8 *cursor;
    s64 length;
    s32 tag;
    s32 classBits;
    s32 error;

    if (result == NULL || (existing = *result) == NULL || !(existing->flags & 1)) {
        object = ASN1_OBJECT_new();
        if (object == NULL) {
            return NULL;
        }
    } else {
        object = existing;
    }
    cursor = *input;
    if (ASN1_get_object(&cursor, &length, &tag, &classBits, remaining) & 0x80) {
        error = 0x65;
        goto fail;
    }
    if (remaining - (cursor - *input) < length) {
        error = 0x65;
        goto fail;
    }
    if (tag != 6) {
        error = 0x72;
        goto fail;
    }
    data = object->data;
    if (data != NULL) {
        if (object->length >= length) {
            goto copy;
        }
        crypto_free(data);
    }
    {
        u8 *newBuffer = crypto_malloc(length);
        object->data = newBuffer;
        object->flags |= 8;
        if (newBuffer == NULL) {
            error = 0x21;
            goto fail;
        }
        data = newBuffer;
    }
copy:
    libc_memcpy(data, cursor, length);
    object->length = length;
    object->f00 = NULL;
    object->f04 = NULL;
    cursor += length;
    if (result != NULL) {
        *result = object;
    }
    *input = cursor;
    return object;
fail:
    ERR_put_error(0xD, 0x81, error, 0, 0);
    if (object != NULL && (result == NULL || *result != object)) {
        asn1_object_free(object);
    }
    return NULL;
}
