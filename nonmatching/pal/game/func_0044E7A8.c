/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 17/188 (17 words differ).
 * First differing words at +0x8, +0xC, +0x14, +0x1C.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_0044E7A8 nonmatching/pal/game/func_0044E7A8.c --diff
 */
#include "vu0.h"

extern u8 *func_0046DD08(s32, s32, s32);

s32 func_0044E7A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    s32 value1;
    u8 *ptr2;
    s32 value3;

    ptr2 = func_0046DD08(0x2018, 0, 16);
    if (ptr2 != 0) {
        value3 = ((s32(*)(s32, s32, s32, s32, s32, s32, s32, s32, s32)) *
                  (s32 *)(ptr2))(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
        value1 = value3;
    } else {
        value1 = 0;
    }
    return value1;
}
