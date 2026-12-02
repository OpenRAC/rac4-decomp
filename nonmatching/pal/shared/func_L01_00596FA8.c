/* cflags: -fno-schedule-insns2 */
/* Not matching yet. BYTES 12/28 (6 words differ).
 * Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L01_00596FA8 nonmatching/pal/shared/func_L01_00596FA8.c --diff
 */
#include "common.h"

typedef unsigned int Quadword __attribute__((vector_size(16)));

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
    obj->f19 = 0;
    obj->f20 = 0;
    obj->f0 = (Quadword){0, 0, 0, 0};
    obj->f1C = arg3;
    obj->f14 = arg2;
    obj->f10 = arg1;
}
