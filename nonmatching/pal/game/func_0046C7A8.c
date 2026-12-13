/* PAL SCES_532.85 near miss. BYTES 7/104 (6 words differ).
 * First differing words at +0x0, +0x8, +0x14, +0x1C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_0046C7A8 nonmatching/pal/game/func_0046C7A8.c --diff
 */
#include "common.h"
extern int *D_00221530, *D_00221520, *D_0022152C;
extern int D_00221524, D_00221528;
extern void func_00453E20(void *, int, int);
u32 func_0046C7A8(int count, int *base) {
    D_00221530 = base + count;
    D_00221520 = base;
    D_0022152C = base;
    D_00221524 = 0;
    D_00221528 = 0;
    func_00453E20(base, 0, count * 4);
    return ((u32)D_00221530 + 63) & ~63;
}
