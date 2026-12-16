#include "common.h"

extern void func_L05_004F3E38(u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern void func_L05_004F3EC8(u8 *);

void func_L05_004F3CF8(u8 *arg0) {
    u8 *a1 = *(u8 **)(arg0 + 0xAC);

    switch (*(u8 *)(arg0 + 0x20)) {
    case 0:
        func_L05_004F3E38(arg0);
        break;
    case 1:
        if (*(u8 *)(a1 + 0x11) == 0) {
            func_00473A88(arg0, 2, -1);
        }
        break;
    case 2:
        if (*(u8 *)(a1 + 0x11) == 1) {
            func_00473A88(arg0, 4, -1);
        } else {
            *(f32 *)(a1 + 0x14) += 0.03f;
            if (*(f32 *)(a1 + 0x14) >= 1.0f) {
                *(f32 *)(a1 + 0x14) = 1.0f;
                func_00473A88(arg0, 3, -1);
            }
        }
        break;
    case 3:
        if (*(u8 *)(a1 + 0x11) == 1) {
            func_00473A88(arg0, 4, -1);
        }
        break;
    case 4:
        if (*(u8 *)(a1 + 0x11) == 0) {
            func_00473A88(arg0, 2, -1);
        } else {
            *(f32 *)(a1 + 0x14) -= 0.03f;
            if (*(f32 *)(a1 + 0x14) <= 0.0f) {
                *(f32 *)(a1 + 0x14) = 0.0f;
                func_00473A88(arg0, 1, -1);
            }
        }
        break;
    }

    func_L05_004F3EC8(arg0);
}
