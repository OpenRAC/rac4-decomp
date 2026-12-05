/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near miss.
 * SIZE ours 164 / disc 160. The length counter uses v0 instead of v1, the
 * backward loop decrement reads v1 instead of a3, and the final store is
 * outside the return delay slot.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00536410 nonmatching/pal/l00_multiplayer_menu/func_L00_00536410.c --diff
 */
#include "common.h"

void func_L00_00536410(u8 **output, s32 length)
{
    u8 *cursor = *output;

    if (length < 0x80) {
        *cursor++ = length;
    } else {
        s32 count = 0;
        s32 rest = length;
        u8 *bytes;
        s32 before;

        for (; rest > 0; ++count) {
            rest >>= 8;
        }
        bytes = cursor + 1;
        *cursor = count | 0x80;
        cursor = bytes;
        before = count;
        count = before - 1;
        if (before > 0) {
            cursor += before;
            do {
                bytes[count] = length;
                before = count;
                count = before - 1;
                length >>= 8;
            } while (before > 0);
        } else {
            cursor += before;
        }
    }
    *output = cursor;
}
