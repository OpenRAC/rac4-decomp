#include "common.h"

extern s32 D_0021DDB4;

s32 func_00497458(s32, s32);

s64 func_0049A3A8(s32 arg0) {
    s64 ret = 0;
    s32 t;

    if (D_0021DDB4 == 0) {
        ret = (t = func_00497458(arg0, 0) != 0);
    }
    return ret;
}
