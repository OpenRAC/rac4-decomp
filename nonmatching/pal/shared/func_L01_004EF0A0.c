/* cflags: @ee29 -O2 -G0 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 4/52 (3 words differ).
 * First differing words at +0x14, +0x18, +0x20.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004EF0A0 nonmatching/pal/shared/func_L01_004EF0A0.c --diff
 */
#include "vu0.h"

f32 func_L01_004EF0A0(u8 *arg0) {
    u8 *ptr0;
    u8 *ptr1;
    f32 offset;

    ptr0 = *(u8 **)(*(u8 **)(arg0 + 0xAC) + 0x2F4);
    if (ptr0 != 0) {
        ptr1 = *(u8 **)(ptr0 + 0xAC);
        goto block9;
    }
    offset = 0.5f;
    return *(f32 *)(arg0 + 0x18) - offset;
block9:
    return *(f32 *)(ptr0 + 0x18) - *(f32 *)(ptr1 + 0x18);
}
