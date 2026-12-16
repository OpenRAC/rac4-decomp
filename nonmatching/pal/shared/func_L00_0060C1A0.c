/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 20/192 (20 words differ).
 * First differing words at +0x4, +0x8, +0x10, +0x18.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0060C1A0 nonmatching/pal/shared/func_L00_0060C1A0.c --diff
 */
#include "vu0.h"

extern s32 func_00491450(s32);
extern void func_00492410(s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_L00_0060C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    u8 scratch[0xC] __attribute__((aligned(16)));
    s32 value1;

    value1 = func_00491450(2);
    if (value1 != 0) {
        *(s32 *)(scratch) = arg7;
        *(s32 *)(scratch + 0x8) = arg8;
        func_00492410(value1, arg0, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    return value1;
}
