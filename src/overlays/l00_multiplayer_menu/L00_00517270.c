/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

extern u8 *func_L00_0052D718(s32);

s32 func_L00_00517270(s32 arg0, u8 *arg1) {
    s32 ret = 0;
    u8 *p = func_L00_0052D718(arg0);
    if (p != NULL && arg1 != NULL) {
        ret = 1;
        *(u64 *)(arg1 + 8) = *(u32 *)p;
        *(s32 *)(arg1 + 0x10) = *(s32 *)(p + 8);
        *(s32 *)arg1 = *(s32 *)(p + 4);
    }
    return ret;
}
