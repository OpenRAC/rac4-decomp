/* cflags: -O2 -G0 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. SIZE ours 32 / disc 28 in all 13 copies.
 * This version clears the full 16-byte field. The compiler materializes a zero
 * quadword with POR before SQ. The rest of the stores and the return match.
 * No relocations. Reproduce with python3 tools/check_func.py --version pal
 * func_L01_00596FA8 nonmatching/pal/shared/func_L01_00596FA8.c --diff.
 */
#include "common.h"

typedef int Quadword __attribute__((mode(TI)));

typedef struct {
    Quadword f0;
    s32 f10, f14;
    u8 pad18;
    u8 f19;
    u8 pad1A[2];
    f32 f1C;
    s32 f20;
} Type1;

/* Initialize three input fields and clear the remaining state. */
void func_L01_00596FA8(Type1 *obj, s32 arg1, s32 arg2, f32 arg3) {
    obj->f10 = arg1;
    obj->f14 = arg2;
    obj->f1C = arg3;
    obj->f0 = 0;
    obj->f20 = 0;
    obj->f19 = 0;
}
