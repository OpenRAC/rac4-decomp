/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004EA8A0. */
#include "common.h"

extern void *func_L00_00526A08(void *);
extern s32 func_L00_0051F1A0(void *, s32, s32, u32, s32, s32, s32);

s32 func_L00_00526BA0(s32 a0, s32 a1, s32 a2, void *a3, s32 a4) {
    s32 flag = 0x800;
    s32 ret = 0;
    void *p;
    s32 buf[1];

    if (a4 != 2) {
        flag = 0;
    }
    p = func_L00_00526A08(a3);
    if (p != 0) {
        if (func_L00_0051F1A0(p, a2, (s32)buf, 0xFFFFFFFF, a1, a0, flag) == 0) {
            ret = buf[0];
        }
    }
    return ret;
}
