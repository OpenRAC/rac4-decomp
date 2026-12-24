/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"

typedef struct {
    void *f00;
    void *f04;
    s32 references;
    s32 length;
    u8 *data;
    u32 flags;
} MenuSharedObject;

extern u8 *func_L00_004FACD8(s32);
extern void func_L00_004FAD28(void *);
extern void *func_0011A370(void *, const void *, u32);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void *func_L00_00535830(void);
extern void func_L00_00535898(MenuSharedObject *);
extern s32 func_L00_00535C18(u8 **input, s64 *lenOut, s32 *tagOut, s32 *classOut, s64 remaining);

/* Parses a DER object identifier into a new or reused object. */
MenuSharedObject *func_L00_00535680(MenuSharedObject **result, u8 **input, s64 remaining)
{
    MenuSharedObject *object;
    MenuSharedObject *existing;
    u8 *data;
    u8 *cursor;
    s64 length;
    s32 tag;
    s32 classBits;
    s32 error;

    if (result == NULL || (existing = *result) == NULL || !(existing->flags & 1)) {
        object = func_L00_00535830();
        if (object == NULL) {
            return NULL;
        }
    } else {
        object = existing;
    }
    cursor = *input;
    if (func_L00_00535C18(&cursor, &length, &tag, &classBits, remaining) & 0x80) {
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
        func_L00_004FAD28(data);
    }
    {
        u8 *newBuffer = func_L00_004FACD8(length);
        object->data = newBuffer;
        object->flags |= 8;
        if (newBuffer == NULL) {
            error = 0x21;
            goto fail;
        }
        data = newBuffer;
    }
copy:
    func_0011A370(data, cursor, length);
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
    func_L00_004F84C8(0xD, 0x81, error, 0, 0);
    if (object != NULL && (result == NULL || *result != object)) {
        func_L00_00535898(object);
    }
    return NULL;
}
