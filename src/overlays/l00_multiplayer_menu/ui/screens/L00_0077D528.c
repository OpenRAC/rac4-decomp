/* cflags: @divpad */
#include "common.h"

extern s32 func_L00_005C0880(s32, s32, f32);
extern f32 D_002203FC;
f32 D_gp_f = 0.0f;

/* Returns the width of a string in pixels of a 512 wide screen, or 0 if there is no string or
   length. */
f32 func_L00_0077D528(s32 arg0, s32 arg1, s32 text, s32 length) {
    f32 width;

    if (text != 0 && length != 0) {
        width = (f32)func_L00_005C0880(text, length, D_gp_f);
        width = width / D_002203FC;
    } else {
        width = 0.0f;
    }
    return width * 512.0f;
}
