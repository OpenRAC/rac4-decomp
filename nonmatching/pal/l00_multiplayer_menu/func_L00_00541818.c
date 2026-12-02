/* cflags: -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 280 / disc 276. The method handles flag 0x800 and otherwise delegates to the existing reader. Delimiter scanning and exit scheduling differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00541818.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00541818
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00541818.c --diff. */
#include "common.h"

extern s32 func_L00_005200D8(void *, u8 *, s32, u8 *, s32, u32);
extern s32 func_L00_005206F0(u8 *, s32 *, const u8 *, s32, s32, u32);
extern s32 func_L00_005212C8(void *, s32, s32);
extern void *func_0011A518(void *, s32, u32);

s32 func_L00_00541818(u8 *output, s32 *written, const u8 *input, s32 length, s32 minimum, u32 flags)
{
    s32 delimiter;
    s32 i;
    const u8 *end;
    const u8 *data;

    if (!(flags & 0x800)) {
        return func_L00_005206F0(output, written, input, length, minimum, flags & ~0x800U);
    }
    if (length < minimum || length < 10 || input[0] != 2) {
        return 2;
    }
    end = input + length;
    for (delimiter = 1; delimiter < length; ++delimiter) {
        if (input[delimiter] == 0) {
            break;
        }
    }
    if (delimiter < 9 || delimiter == length) {
        return 2;
    }
    for (i = delimiter - 8; i < delimiter; ++i) {
        if (input[i] != 3) {
            return 2;
        }
    }
    data = input + delimiter + 1;
    *written = end - data;
    while (data != end) {
        *output++ = *data++;
    }
    return 0;
}
