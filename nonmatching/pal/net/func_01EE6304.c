/* cflags: @ee296 -Os -G0 */
/* PAL SCES_532.85 near miss. BYTES 3/88 (1 words differ).
 * First differing word at +0x1C.
 * Review the control flow and delay slots.
 * Reproduce with python3 tools/check_func.py --version pal func_01EE6304 nonmatching/pal/net/func_01EE6304.c --diff
 */
#include "common.h"

extern void *func_0011A518(void *dest, s32 value, u32 size);

void func_01EE6304(u8 *base)
{
    s32 i = 0;
    base += 0x3538;

    do {
        func_0011A518(base + i * 0x268, 0, 0x268);
        ++i;
    } while (i < 2);
    *(s32 *)(base + 0x4D0) = 0;
}
