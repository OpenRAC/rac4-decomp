/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 26/184 (20 words differ).
 * First differing words at +0x0, +0x4, +0x8, +0x10.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_005B4F98 nonmatching/pal/shared/func_L01_005B4F98.c --diff
 */
#include "vu0.h"

extern u8 *func_00476F40(u8 *);

void func_L01_005B4F98(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u8 scratch[0x94] __attribute__((aligned(16)));
    u8 *ptr1;
    s32 value2;

    ptr1 = func_00476F40(arg0);
    if (ptr1 != 0) {
        *(u16 *)(arg0 + 0x34) = (*(u16 *)(arg0 + 0x34) & 0xFFFD);
        *(u8 *)(ptr1 + 0x16) = arg7;
        *(u8 *)(ptr1 + 0x15) = arg1;
        *(u8 *)(ptr1 + 0x17) = arg2;
        *(s32 *)(ptr1 + 0x48) = arg3;
        *(u16 *)(ptr1 + 0x4C) = arg4;
        value2 = *(s32 *)(scratch + 0x90);
        *(s32 *)(ptr1 + 0x44) = ((arg5 & 0xFFFF) | (arg6 << 16));
        *(u16 *)(ptr1 + 0x4E) = value2;
    }
}
