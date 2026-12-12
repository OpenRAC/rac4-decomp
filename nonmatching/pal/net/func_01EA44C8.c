/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 1/88 (1 words differ).
 * First differing word at +0x2C.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_01EA44C8 nonmatching/pal/net/func_01EA44C8.c --diff
 */
#include "common.h"
extern s32 D_001AF9A8[];
extern s32 func_01EA0668(u32);

s32 func_01EA44C8(s32 index) {
    s32 *slot;
    if ((u32)index < 256) {
        slot = &D_001AF9A8[index];
        if (!*slot) *slot = func_01EA0668(0x1A0);
        return *slot;
    }
    return 0;
}
