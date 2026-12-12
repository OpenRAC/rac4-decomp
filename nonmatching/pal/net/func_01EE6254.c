/* cflags: @ee296 -Os -G0 */
/* PAL SCES_532.85 near miss. BYTES 3/88 (1 words differ).
 * First differing word at +0x1C.
 * Review the control flow and delay slots.
 * Reproduce with python3 tools/check_func.py --version pal func_01EE6254 nonmatching/pal/net/func_01EE6254.c --diff
 */
#include "common.h"
extern void *func_0011A518(void *, s32, u32);
void func_01EE6254(u8 *base) {
    s32 i;
    for (i = 0; i < 11; i++)
        func_0011A518(base + i * 0x268, 0, 0x268);
    *(s32 *)(base + 0x1A78) = 0;
}
