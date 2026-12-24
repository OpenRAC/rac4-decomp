/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern s32 func_00406640(s32 offset, s32 count, s32 *offsets);

/* Reorder the bytes of each listed word before end. */
s32 func_003FC390(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    s32 value;

    for (; (s32)cursor < (s32)end; cursor++) {
        if (func_00406640((s32)cursor - (s32)base, count, (s32 *)offsets) > 0) {
            value = *(s32 *)cursor;
            *(s32 *)cursor = ((value << 16) & 0xFF0000) | ((value >> 8) & 0xFF) | ((value << 8) & 0xFF000000) | ((value >> 16) & 0xFF00);
        }
    }
    return 0;
}
