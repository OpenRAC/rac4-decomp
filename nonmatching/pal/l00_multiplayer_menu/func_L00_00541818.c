/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near miss.
 * BYTES 131/276 (48 words differ). Delimiter scanning and exit scheduling differ.
 * The flagged path accepts lengths from 10 up to, but excluding, the limit.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00541818 nonmatching/pal/l00_multiplayer_menu/func_L00_00541818.c --diff
 */
#include "common.h"

extern s32 func_L00_005206F0(u8 *, s32 *, const u8 *, s32, s32, s32);

s32 func_L00_00541818(u8 *output, s32 *written, const u8 *input, s32 length, s32 limit, s32 flags)
{
    s32 delimiter;
    s32 i;
    const u8 *end;
    const u8 *data;
    const u8 *start;

    if (!(flags & 0x800)) {
        return func_L00_005206F0(output, written, input, length, limit, flags & ~0x800);
    }
    if (length >= limit)
        goto invalid;
    if (length < 10)
        return 2;
    start = input;
    if (*start != 2)
        goto invalid;
    end = start + length;
    delimiter = 1;
    while (delimiter < length && input[delimiter] != 0) {
        ++delimiter;
    }
    if (delimiter < 9 || delimiter == length) {
        return 2;
    }
    for (i = delimiter - 8; i < delimiter; ++i) {
        if (input[i] != 3) {
            goto invalid;
        }
    }
    ++delimiter;
    data = input + delimiter;
    *written = end - data;
    while (data != end) {
        *output++ = *data++;
    }
    return 0;

invalid:
    return 2;
}
