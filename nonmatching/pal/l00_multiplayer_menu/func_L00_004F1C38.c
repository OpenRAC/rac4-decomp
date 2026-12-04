/* cflags: -G0 -fno-schedule-insns -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss.
 * BYTES 2/24 (2 words differ). The mask and OR use a0 instead of v1. The two L00 callers pass 2 and 5 and use
 * the halfword results.
 * The 24-byte body matches the separate PAL function 005669D0 and contains no relocations.
 * Run python3 tools/check_func.py --version pal func_L00_004F1C38
 * nonmatching/pal/l00_multiplayer_menu/func_L00_004F1C38.c --diff.
 */
#include "common.h"

/* Swap the low two bytes and clear the upper half. */
u32 func_L00_004F1C38(u32 value) {
    u32 r = (value << 8) & 0xFF00;

    value = (value >> 8) & 0xFF;
    r = r | value;
    return r;
}
