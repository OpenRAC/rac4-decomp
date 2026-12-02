/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE 556/568. Decodes the tag and payload, with allocation rollback on error. The two copying branches and their cursor updates differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00535800 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00535800
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00535800.c --diff. */
#include "pal/l00_hash_table.h"

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    u8 pad0C[4];
    u64 flags;
} PalMenuEncodedInteger;

extern void *func_L00_00536290(s32);
extern void func_L00_005367F8(void *);
extern s32 func_L00_00535C18(u8 **, s64 *, s32 *, s32 *, s64);
extern void *func_0011A370(void *, const void *, u32);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

PalMenuEncodedInteger *func_L00_00535800(PalMenuEncodedInteger **result, u8 **input, s64 remaining)
{
    PalMenuEncodedInteger *integer;
    u8 *cursor;
    s64 length;
    s32 type, classBits;
    u8 *data;
    s32 error;

    if (result != NULL && *result != NULL) {
        integer = *result;
    } else {
        integer = func_L00_00536290(2);
        if (integer == NULL) {
            return NULL;
        }
        integer->type = 2;
    }
    cursor = *input;
    if ((func_L00_00535C18(&cursor, &length, &type, &classBits, remaining) & 0x80) ||
        remaining - (cursor - *input) < length) {
        error = 0x65;
        goto fail;
    }
    if (type != 2) {
        error = 0x71;
        goto fail;
    }
    data = func_L00_004FB1D8((s32)length + 1);
    if (data == NULL) {
        error = 0x21;
        goto fail;
    }
    if (*cursor & 0x80) {
        u8 *out = data;
        s32 count;

        integer->type = 0x102;
        if (*cursor == 0xFF) {
            ++cursor;
            --length;
        }
        count = (s32)length;
        while (count > 0) {
            *out++ = ~*cursor++ + 1;
            --count;
        }
    } else {
        integer->type = type;
        if (*cursor == 0 && length != 1) {
            ++cursor;
            --length;
        }
        func_0011A370(data, cursor, (u32)length);
        cursor += (s32)length;
    }
    if (integer->data != NULL) {
        func_L00_004FB228(integer->data);
    }
    integer->data = data;
    integer->length = (s32)length;
    if (result != NULL) {
        *result = integer;
    }
    *input = cursor;
    return integer;

fail:
    func_L00_004F89C8(0xD, 0x80, error, 0, 0);
    if (integer != NULL && (result == NULL || *result != integer)) {
        func_L00_005367F8(integer);
    }
    return NULL;
}
