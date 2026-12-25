/* cflags: @divpad */
#include "common.h"

extern s32 func_00453CE8(void *);
extern void func_00481900(u8 *, s32, void *, s32, s32, s32, f32);
extern f32 func_00475FB0(f32 first, f32 last, f32 fraction);
extern s32 func_L01_004C3740(u8 *, s32);

s32 func_L01_004C3660(u8 *arg0, s32 arg1) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    switch (arg1) {
    case 0:
        *(s32 *)(vars + 0x4B4) = 0x25;
        break;
    case 1:
        if (func_00453CE8(vars + 0x4B4) != 0) {
            func_00481900(arg0, 4, (void *)func_L01_004C3740, 0, 0, 0, 0.0f);
        }
        if (*(s32 *)(vars + 0x4B4) < 0x11) {
            f32 r = (f32)*(s32 *)(vars + 0x4B4) / 17.0f;
            *(f32 *)(arg0 + 0x70) = *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24)
                * func_00475FB0(1.0f, 1.5f, 1.0f - r);
        }
        break;
    case 2:
        break;
    }
    return 1;
}
