/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 336 / disc 328. The method handles flag 0x800 and otherwise delegates to the existing padding routine. Entry scheduling and the byte-refill loop differ.
 * Reproduce with tools/check_func.py --version pal func_L00_005416D0.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_005416D0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005416D0.c --diff. */
#include "common.h"

extern s32 func_L00_005200D8(void *, u8 *, s32, u8 *, s32, u32);
extern s32 func_L00_005206F0(u8 *, s32 *, const u8 *, s32, s32, u32);
extern s32 func_L00_005212C8(void *, s32, s32);
extern void *func_0011A518(void *, s32, u32);

s32 func_L00_005416D0(void *stream, u8 *output, s32 capacity, u8 *input, s32 length, u32 flags)
{
    s32 i;
    u8 *padding;
    s32 count;
    s32 overhead;

    if (!(flags & 0x800)) {
        return func_L00_005200D8(stream, output, capacity, input, length, flags & ~0x800U);
    }
    if (stream == NULL) {
        return 2;
    }
    if (capacity < length + 11) {
        return 1;
    }
    padding = output + capacity - length;
    for (i = length - 1; i >= 0; i--) {
        padding[i] = input[i];
    }
    overhead = length + 3;
    padding = output;
    *padding++ = 0;
    count = capacity - overhead - 8;
    *padding++ = 2;
    func_L00_005212C8(stream, (s32)padding, count);
    for (i = 0; i < count; i++) {
        if (padding[i] == 0) {
            func_L00_005212C8(stream, (s32)(padding + i), 1);
            i--;
        }
    }
    padding += count;
    func_0011A518(padding, 3, 8);
    padding[8] = 0;
    return 0;
}
