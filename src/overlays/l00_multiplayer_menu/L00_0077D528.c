/* cflags: @divpad */
#include "common.h"

extern s32 func_L00_005C0880(s32, s32, f32);
extern f32 D_002203FC;
f32 D_gp_f = 0.0f;

f32 func_L00_0077D528(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 r;

    if (arg2 != 0 && arg3 != 0) {
        r = (f32)func_L00_005C0880(arg2, arg3, D_gp_f);
        r = r / D_002203FC;
    } else {
        r = 0.0f;
    }
    return r * 512.0f;
}
