/* PAL SCES_532.85 near miss. BYTES 4/40 (4 words differ).
 * First differing words at +0x4, +0xC, +0x14, +0x1C.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_00453E48 nonmatching/pal/game/func_00453E48.c --diff
 */
#include "vu0.h"

void func_00453E48(u8 *arg0, s32 arg1) {
    do {
        qzero((vu0_q *)arg0);
        arg1 -= 16;
        arg0 += 16;
        if (arg1 <= 0)
            break;
        qzero((vu0_q *)arg0);
        arg1 -= 16;
        arg0 += 16;
    } while (arg1 > 0);
}
