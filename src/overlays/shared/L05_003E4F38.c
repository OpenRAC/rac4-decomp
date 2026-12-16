#include "common.h"

void func_L05_003E50A8(u8 *);
void func_00473A88(u8 *, s32, s32);
void func_L05_003E50D8(u8 *);

void func_L05_003E4F38(u8 *arg0) {
    u8 *a0;

    if (*(u8 *)(arg0 + 0x20) == 0) {
        func_L05_003E50A8(arg0);
    }

    a0 = *(u8 **)(arg0 + 0xAC);
    switch (*(u8 *)(arg0 + 0x20)) {
        case 1:
            if (*(u8 *)(a0 + 0xC) == 0) {
                func_00473A88(arg0, 2, -1);
            }
            break;
        case 2:
            if (*(u8 *)(a0 + 0xC) == 1) {
                func_00473A88(arg0, 4, -1);
            } else {
                *(f32 *)(a0 + 8) += 0.03f;
                if (*(f32 *)(a0 + 8) >= 1.0f) {
                    *(f32 *)(a0 + 8) = 1.0f;
                    func_00473A88(arg0, 3, -1);
                }
                func_L05_003E50D8(arg0);
            }
            break;
        case 3:
            if (*(u8 *)(a0 + 0xC) == 1) {
                func_00473A88(arg0, 4, -1);
            }
            break;
        case 4:
            if (*(u8 *)(a0 + 0xC) == 0) {
                func_00473A88(arg0, 2, -1);
            } else {
                *(f32 *)(a0 + 8) -= 0.03f;
                if (*(f32 *)(a0 + 8) <= 0.0f) {
                    *(f32 *)(a0 + 8) = 0.0f;
                    func_00473A88(arg0, 1, -1);
                }
                func_L05_003E50D8(arg0);
            }
            break;
    }
}
