/* cflags: @ee29 -O2 -G0 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 11/72 (3 words differ).
 * First differing words at +0x24, +0x28, +0x30.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0048CCA8 nonmatching/pal/l01_dreadzone_station/func_L01_0048CCA8.c --diff
 */
#include "common.h"
f32 func_L01_005DAE60(f32, s32, f32, f32, s32);
f32 func_L01_0048CCA8(void *a, void *b, f32 c) {
    if (*(u8 *)((u8 *)a + 0x20) != 4 || *(u8 *)((u8 *)b + 0x168) == 0) {
        c = func_L01_005DAE60(*(f32 *)((u8 *)b + 0xdac), *(s32 *)((u8 *)b + 0x1b0), *(f32 *)((u8 *)b + 0x1b4), c, 1);
    }
    return c;
}
