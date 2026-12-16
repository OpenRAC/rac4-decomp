/* PAL SCES_532.85 near miss. SIZE ours 68 / disc 56. BYTES 12/68 including the unmatched tail.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_0046CAB8 nonmatching/pal/game/func_0046CAB8.c --diff
 */
#include "vu0.h"
void func_0046CAB8(u8 *m, int *value, int *bits) {
    u8 *p = *(u8 **)(m + 36);
    int i = p[44];
    if (i) {
        int offset = i << 4;
        int n = *(s16 *)((u8 *)((u32)p + offset) + 2);
        *value = n;
        *bits = 30 - plzcw_asm((u32)n << 1);
    } else {
        *value = 0;
        *bits = 0;
    }
}
