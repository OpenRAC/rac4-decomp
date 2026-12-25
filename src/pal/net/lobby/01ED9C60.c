/* cflags: @ee296 -O2 -G0 */
#include "common.h"

s32 func_01ED9C60__pal(s32 arg0, s32 arg1) {
    if (arg0 == 3) {
        goto block11;
    }
    if (((u32)(arg0) < (u32)(3)) != 0) {
        goto block14;
    }
    if (((u32)(arg0) < (u32)(7)) == 0) {
        goto block14;
    }
    if (((u32)(arg1) < (u32)(2)) != 0) {
        goto block14;
    }
block11: ;
    return 1;
block14: ;
    return 0;
}
