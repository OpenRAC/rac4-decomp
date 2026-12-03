/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_0053C890();
extern s32 func_0053CF40();
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_00541C78(s32, s32, s32, s32, s32);
extern s32 func_L00_00541CF8(s32, s32);

s32 func_L00_0052E040(s32 arg0, s32 arg1, s32 arg2) {
    s32 b;
    s32 a;
    s32 t;

    a = -1;
    b = -1;
    if (arg1 != 0) {
        t = func_L00_00541CF8(arg0, func_0053CF40());
        if (t == 0) {
            return 0;
        }
        a = func_L00_00541C78(t, 1, arg1, 1, 0);
    }
    if (arg2 != 0) {
        t = func_L00_00541CF8(arg0, func_0053C890());
        if (t == 0) {
            return 0;
        }
        b = func_L00_00541C78(t, 2, arg2, 1, 0);
    }
    if (a == -1) {
        if (b == a) {
            func_L00_004F84C8(0xB, 0xE2, 0x9E, 0, 0);
            return 0;
        }
    }
    if (a == 0) {
        if (b == 0) {
            return 0;
        }
        if (b == -1) {
            return 0;
        }
    }
    if (a == -1) {
        if (b == 0) {
            return 0;
        }
    }
    if ((a > 0 && b == -1) || (a == -1 && b > 0)) {
        return (b < a) ? a : b;
    }
    return 1;
}
