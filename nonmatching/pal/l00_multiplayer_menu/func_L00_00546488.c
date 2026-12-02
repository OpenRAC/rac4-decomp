/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 588 / disc 592. Validates the expected tag and routes constructed values separately. Register allocation, the reuse path and the buffer copy differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00546488.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00546488
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00546488.c --diff. */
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

PalEncodedValue *func_L00_00546488(PalEncodedValue **output, u8 **input, s64 limit, s32 expectedTag, s32 expectedClass)
{
    PalEncodedValue *value;
    s32 error = 0;
    u8 *cursor;
    s64 length;
    s32 tag;
    s32 klass;
    s32 header;
    u8 *buffer;
    PalConstructedValue state;

    if (output == NULL || (value = *output) == NULL) {
        value = func_L00_00536770();
        if (value == NULL) {
            return NULL;
        }
    }
    cursor = *input;
    header = func_L00_00535C18(&cursor, (s32)&length, &tag, &klass, limit);
    if ((header & 0x80) || limit - (cursor - *input) < length) {
        error = 0x65;
        goto fail;
    }
    if (tag != expectedTag) {
        error = 0x95;
        goto fail;
    }
    if (header & 0x20) {
        state.header = header;
        state.length = length;
        state.expectedTag = expectedTag;
        state.expectedClass = expectedClass;
        state.input = input;
        state.cursor = cursor;
        state.end = limit != 0 ? cursor + (s32)limit : NULL;
        if (!func_L00_005466D8(value, &state)) {
            goto fail;
        }
        cursor = state.cursor;
    } else {
        if (length != 0) {
            if ((u32)value->length < length + 1 || value->data == NULL) {
                if (value->data != NULL) {
                    func_L00_004FB228(value->data);
                }
                buffer = func_L00_004FB1D8((s32)length + 1);
                if (buffer == NULL) {
                    error = 0x21;
                    goto fail;
                }
            } else {
                buffer = value->data;
            }
            func_0011A370(buffer, cursor, length);
            buffer[length] = 0;
            cursor += length;
        } else {
            if (value->data != NULL) {
                func_L00_004FB228(value->data);
            }
            buffer = NULL;
        }
        value->length = length;
        value->data = buffer;
        value->type = expectedTag;
    }
    if (output != NULL) {
        *output = value;
    }
    *input = cursor;
    return value;

fail:
    if (value != NULL && (output == NULL || *output != value)) {
        func_L00_005367F8(value);
    }
    func_L00_004F89C8(0xD, 0x7E, error, 0, 0);
    return NULL;
}
