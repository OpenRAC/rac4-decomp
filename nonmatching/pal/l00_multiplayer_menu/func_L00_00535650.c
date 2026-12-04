/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* BYTES 61/432. Writes the tag, sign prefix, and payload. The sign and cursor branches still differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00535650 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00535650
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00535650.c --diff. */
#include "pal/l00_hash_table.h"

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    u8 pad0C[4];
    u64 flags;
} PalMenuEncodedInteger;

extern s32 func_L00_00535FB0(s32, s32, s32);
extern void func_L00_00535E08(u8 **, s32, s32, s32, s32);
extern void *func_0011A370(void *, const void *, u32);

s32 func_L00_00535650(const PalMenuEncodedInteger *integer, u8 **output)
{
    s32 prefixByte = 0;
    s32 prefix = 0;
    s32 payload = 1;
    s32 type;
    s32 result;
    u8 *cursor;

    if (integer == NULL || integer->data == NULL) {
        return 0;
    }
    type = integer->type;
    if (integer->length != 0) {
        u8 leading = integer->data[0];
        if (type == 2 && leading >= 0x80) {
            prefix = 1;
        } else if (type == 0x102 && leading > 0x80) {
            prefix = 1;
            prefixByte = 0xFF;
        }
        payload = integer->length + prefix;
    }
    result = func_L00_00535FB0(0, payload, 2);
    if (output == NULL) {
        return result;
    }
    cursor = *output;
    func_L00_00535E08(&cursor, 0, payload, 2, 0);
    if (prefix) {
        *cursor++ = prefixByte;
    }
    if (integer->length == 0) {
        *cursor++ = 0;
    } else if (type == 2) {
        func_0011A370(cursor, integer->data, integer->length);
        cursor += integer->length;
    } else {
        u8 *start = cursor;
        const u8 *source = integer->data;
        s32 remaining = integer->length;
        while (remaining > 0) {
            *cursor++ = ~*source++ + 1;
            --remaining;
        }
        if (!prefix) {
            *start |= 0x80;
        }
    }
    *output = cursor;
    return result;
}
