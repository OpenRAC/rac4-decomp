/* Not matching yet. BYTES 15/276 (5 words differ).
 * Differing instruction offsets include 0x24, 0x28, 0x30, 0x34 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_005497E8 nonmatching/pal/game/func_005497E8.c --diff
 */
#include "common.h"

extern s32 func_00549178(s32);
extern s32 func_005492C0(s32, s32);
extern s32 func_00549300(s32, s32);
extern s32 func_005495E0(s32, s32);
extern s32 func_00549610(s32, s32);
extern u8 *func_0054A290(s32, s32);

f32 func_005497E8(s32 arg0, s32 arg1) {
    s32 a;
    s32 b;
    s32 span;

    if (arg1 == 0) {
        goto zero;
    }
    if (arg1 > 0x1F) {
        arg1 = 0x1F;
    } else {
    }
    if (arg1 <= -1) {
        arg1 = 0;
    }
    if (func_0054A290(arg1, 0)[0x28] == 0) {
zero:
        return 0.0f;
    }
    a = func_005492C0(arg0, arg1);
    b = func_00549300(arg0, arg1);
    if (a == func_00549178(arg1) || a == 9) {
        return 1.0f;
    }
    if (a != 0) {
        b = func_00549610(arg1, b);
    } else {
        b = 0;
    }
    span = func_00549610(arg1, a) - b;
    return (f32)(func_005495E0(arg0, arg1) - b) / (f32)span;
}
