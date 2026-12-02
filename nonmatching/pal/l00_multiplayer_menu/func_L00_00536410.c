/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE 156/160. Emits short or long-form length and advances the cursor. The backward byte loop still uses another counter branch.
 * Reproduce with tools/check_func.py --version pal func_L00_00536410 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00536410
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00536410.c --diff. */
#include "common.h"

void func_L00_00536410(u8 **output, s32 length)
{
    u8 *cursor = *output;

    if (length < 0x80) {
        *cursor++ = length;
    } else {
        s32 rest = length;
        s32 size = 0;
        s32 remaining;
        u8 *bytes;

        while (rest > 0) {
            rest >>= 8;
            ++size;
        }
        *cursor++ = size | 0x80;
        remaining = size;
        bytes = cursor;
        if (remaining-- > 0) {
            cursor += size;
            do {
                bytes[remaining] = length;
                length >>= 8;
            } while (remaining-- > 0);
        } else {
            cursor += size;
        }
    }
    *output = cursor;
}
