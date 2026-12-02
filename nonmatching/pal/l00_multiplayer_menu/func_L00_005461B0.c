/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 492 / disc 496. Validates the tag against the supplied bit mask, delegates tag 3 and adopts a copied payload. The reused-record branch and cleanup differ.
 * Reproduce with tools/check_func.py --version pal func_L00_005461B0.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_005461B0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005461B0.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 492 / disc 500. */
#include "pal/l00_hash_table.h"

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} PalEncodedValue;

typedef struct {
    u8 *cursor;
    u8 pad04[8];
    s32 header;
    s32 expectedTag;
    s32 expectedClass;
    s64 length;
    u8 *end;
    u8 pad24[4];
    u8 **input;
} PalConstructedValue;

extern PalEncodedValue *func_L00_00536770(void);
extern void func_L00_005367F8(PalEncodedValue *);
extern s32 func_L00_00535C18(u8 **, s32, s32 *, s32 *, s64);
extern PalEncodedValue *func_L00_00534998(PalEncodedValue **, u8 **, s64);
extern s32 func_L00_005466D8(PalEncodedValue *, PalConstructedValue *);
extern void *func_0011A370(void *, const void *, u32);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);
extern u64 D_L00_004A3818[];

PalEncodedValue *func_L00_005461B0(PalEncodedValue **output, u8 **input, s64 limit, u64 allowed)
{
    u8 *cursor = *input;
    s64 length;
    s32 tag;
    s32 klass;
    PalEncodedValue *value = NULL;
    u8 *buffer;
    s32 error;

    if (func_L00_00535C18(&cursor, (s32)&length, &tag, &klass, limit) & 0x80) {
        error = 0x65;
        goto fail;
    }
    if (limit - (cursor - *input) < length) {
        error = 0x65;
        goto fail;
    }
    if (tag >= 32) {
        error = 0x87;
        goto fail;
    }
    if (!(allowed & D_L00_004A3818[tag])) {
        error = 0x96;
        goto fail;
    }
    if (tag == 3) {
        return func_L00_00534998(output, input, limit);
    }
    if (output == NULL || (value = *output) == NULL) {
        value = func_L00_00536770();
        if (value == NULL) {
            return NULL;
        }
    }
    if (length != 0) {
        buffer = func_L00_004FB1D8((s32)length + 1);
        if (buffer == NULL) {
            error = 0x21;
            goto fail;
        }
        func_0011A370(buffer, cursor, length);
        buffer[length] = 0;
        cursor += length;
    } else {
        buffer = NULL;
    }
    if (value->data != NULL) {
        func_L00_004FB228(value->data);
    }
    value->data = buffer;
    value->length = length;
    value->type = tag;
    if (output != NULL) {
        *output = value;
    }
    *input = cursor;
    return value;

fail:
    func_L00_004F89C8(0xD, 0x86, error, 0, 0);
    if (value != NULL && (output == NULL || *output != value)) {
        func_L00_005367F8(value);
    }
    return NULL;
}
