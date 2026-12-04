/* cflags: -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 3/64 (2 words differ) in all 16 copies.
 * Index 1 is excluded. Other records pass when their byte at +0x2C is zero.
 * The compiler initializes the result to zero and uses MOVZ to select one.
 * The call resolves to the mapped configuration lookup in all copies.
 * Reproduce with python3 tools/check_func.py --version pal func_00549010
 * nonmatching/pal/game/func_00549010.c --diff.
 */
#include "common.h"

extern void *func_00548D28(s32 index, s32 mode);

s32 func_00549010(s32 index)
{
    s32 result = 1;
    s8 enabled;
    if (index == result) {
        return 0;
    }
    enabled = ((const s8 *)func_00548D28(index, 0))[0x2C];
    if (enabled != 0) {
        result = 0;
    }
    return result;
}
