/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 7/100 (5 words differ).
 * First differing words at +0x4, +0x2C, +0x30, +0x38.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0045C348 nonmatching/pal/shared/func_L01_0045C348.c --diff
 */
#include "vu0.h"

extern s32 func_L01_005AF810(u8 *, vu0_q, f32, f32);
extern s32 func_L00_00621580(u8 *, vu0_q, f32, f32);

s32 func_L01_0045C348(u8 *arg0, vu0_q arg1, f32 f0) {
    s32 value0;
    s32 value1;
    s32 value2;

    if (*(u8 *)(*(u8 **)(arg0 + 0xAC) + 0x614) != 0) {
        value1 = func_L01_005AF810(arg0, vu0_add_z(arg1, vu0_scalar(0x40000000)), 0.220000014f, f0);
        value0 = value1;
    } else {
        value2 = func_L00_00621580(arg0, arg1, 0.140000015f, f0);
        value0 = value2;
    }
    return value0;
}
