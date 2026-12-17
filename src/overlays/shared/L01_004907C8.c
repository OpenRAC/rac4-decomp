#include "common.h"

void *D_gp_obj = 0;
extern void func_L00_00710C10(u8 *);
extern void func_00473A88(u8 *, s32, s32);

s32 func_L01_004907C8(u8 *arg0) {
    u8 *a0;
    s32 v0;

    if (arg0[0x20] != 0) {
        return 0;
    }
    a0 = *(u8 **)(arg0 + 0xAC);
    arg0[0x30] = 0xFF;
    if (*(s32 *)(a0 + 0x6C) >= 0) {
        *(s32 *)(a0 + 0x80) = 1;
    }
    v0 = *(s32 *)(a0 + 0x70);
    *(s32 *)(a0 + 0x84) = (v0 < 0) ? 0 : (s32)((f32)v0 * 60.0f);
    func_L00_00710C10(arg0);
    D_gp_obj = arg0;
    func_00473A88(arg0, 1, -1);
    return 1;
}
