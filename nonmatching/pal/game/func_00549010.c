/* cflags: @ee296 -O2 -G0 */
/* Not matching yet. BYTES 12/64 (5 words differ).
 * Differing instruction offsets include 0xC, 0x20, 0x24, 0x28 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_00549010 nonmatching/pal/game/func_00549010.c --diff
 */
#include "common.h"

extern void *func_0054A290(s32 index, s32 mode);

s32 func_00549010(s32 index)
{
    s32 result = 1;

    if (index != 1) {
        const s8 *configuration = func_0054A290(index, 0);
        if (configuration[0x2C] != 0)
            result = 0;
    } else {
        result = 0;
    }
    return result;
}
