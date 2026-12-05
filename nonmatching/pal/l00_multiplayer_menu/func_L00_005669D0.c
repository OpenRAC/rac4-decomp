/* cflags: -G0 -fno-schedule-insns -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss.
 * BYTES 2/24 (2 words differ). The mask and OR use a0 instead of v1. Both PAL callers mask the input to 16 bits.
 * The body matches the retail bytes of 004F1C38 and has no relocations.
 * Run python3 tools/check_func.py --version pal func_L00_005669D0 nonmatching/pal/l00_multiplayer_menu/func_L00_005669D0.c --diff.
 */
#include "common.h"

/* Swap the low two bytes and clear the upper half. */
u32 func_L00_005669D0(u32 value) {
    u32 r = (value << 8) & 0xFF00;

    value = (value >> 8) & 0xFF;
    r = r | value;
    return r;
}
