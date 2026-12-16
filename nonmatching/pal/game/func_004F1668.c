/* cflags: -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 7/76 (3 words differ).
 * First differing words at +0x30, +0x34, +0x38.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_004F1668 nonmatching/pal/game/func_004F1668.c --diff
 */
#include "common.h"

extern s32 func_00138D70(s32);
extern s32 D_0021DEF4;
extern s32 D_00221FF0;
extern s32 D_00221FF4;

s32 func_004F1668(s32 value)
{
    while (func_00138D70(0) == value && D_0021DEF4 == 0) {
    }
    D_00221FF0 = 1;
    D_00221FF4 = 0;
    return 1;
}
