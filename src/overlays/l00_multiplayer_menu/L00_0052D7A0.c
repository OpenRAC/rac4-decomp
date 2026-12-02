/* cflags: -fno-schedule-insns2 */
#include "common.h"

extern s32 func_0052D478(s32, s32);

// Compares the first words of two records; when both equal 1, returns func_0052D478 on the second words, otherwise the difference.
s32 func_L00_0052D7A0(s32 *arg0, s32 *arg1) {
    s32 a = arg0[0];
    s32 d = a - arg1[0];

    if (d == 0 && a == 1) {
        d = func_0052D478(arg0[1], arg1[1]);
    }
    return d;
}
