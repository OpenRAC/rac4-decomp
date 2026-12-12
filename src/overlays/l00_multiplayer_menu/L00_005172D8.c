/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern s32 func_L00_005363C0(u8 *, s32);

// When the call returns positive and out is set, fills out from the child at 0xC and returns 1.
s32 func_L00_005172D8(u8 *arg0, u8 *arg1) {
    s32 var_s2 = 0;

    if (func_L00_005363C0(arg0, 0) > 0) {
        if (arg1 != 0) {
            if (*(u8 **)(arg0 + 0xC) != 0) {
                *(s64 *)(arg1 + 8) = *(s32 *)*(u8 **)(arg0 + 0xC);
                var_s2 = 1;
                *(s32 *)(arg1 + 0x10) = *(s32 *)(*(u8 **)(arg0 + 0xC) + 4);
                *(s32 *)arg1 = 0x2D;
            }
        }
    }
    return var_s2;
}
