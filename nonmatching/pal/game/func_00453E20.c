/* PAL SCES_532.85 near miss. BYTES 4/40 (4 words differ).
 * First differing words at +0x4, +0xC, +0x14, +0x1C.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_00453E20 nonmatching/pal/game/func_00453E20.c --diff
 */
#include "common.h"

void func_00453E20(s32 *arg0, s32 arg1, s32 arg2) {
    do {
        *arg0++ = arg1;
        arg2 -= 4;
        if (arg2 <= 0)
            break;
        *arg0++ = arg1;
        arg2 -= 4;
    } while (arg2 > 0);
}
