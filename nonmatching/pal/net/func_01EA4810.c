/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 1/148 (1 words differ).
 * First differing word at +0x48.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EA4810 nonmatching/pal/net/func_01EA4810.c --diff
 */
#include "common.h"

extern s32 func_01EA0668(u32 size);

s32 func_01EA4810(s32 *table, u32 index, s32 *out)
{
    s32 *slot;
    if (!out) return 0x17;
    *out = 0;
    if (index >= 256) return 0x17;
    if (!table) return 10;
    slot = table + index;
    if (!*slot) {
        *slot = func_01EA0668(44);
        if (!*slot) return 22;
    }
    *out = *(s32 *)((u8 *)table + (index << 2));
    return 0;
}
