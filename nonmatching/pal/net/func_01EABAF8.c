/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 14/280 (6 words differ).
 * First differing words at +0xC4, +0xC8, +0xCC, +0xD0.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_01EABAF8 nonmatching/pal/net/func_01EABAF8.c --diff
 */
#include "common.h"
typedef struct {
    u32 seconds, ticks, micros, last;
} Clock;
extern Clock D_001B2468;
extern u8 D_00168C21;
extern s32 func_01EABA88(void);
extern u32 func_01EABAE8(void);
s32 func_01EABAF8(void) {
    u32 now, delta;
    if (!D_00168C21 && func_01EABA88())
        return 1600;
    now = func_01EABAE8();
    delta = now - D_001B2468.last;
    D_001B2468.last = now;
    if (delta) {
        D_001B2468.ticks += delta;
        while (D_001B2468.ticks > (288000U * 1024U)) {
            D_001B2468.seconds++;
            D_001B2468.ticks -= (288000U * 1024U);
        }
        D_001B2468.micros = (u32)(D_001B2468.ticks / 294.912f);
    }
    return 0;
}
