#include "common.h"

extern void func_L05_003E1ED0(void);
extern void func_004E1F90(s32, s32, u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern void func_L05_003E1F28(u8 *);

void func_L05_003E1CA0(u8 *arg0) {
    u8 *s1;

    if (arg0[0x20] == 0) {
        func_L05_003E1ED0();
    }

    s1 = *(u8 **)(arg0 + 0xAC);
    switch (arg0[0x20]) {
    case 1:
        if (s1[0xC] == 0) {
            func_00473A88(arg0, 2, -1);
        }
        break;
    case 2: {
        s32 first;
        u8 flags = arg0[0xBE];
        if ((flags ^ 1) & 1) {
            first = 1;
            arg0[0xBE] = flags | 1;
        } else {
            first = 0;
        }
        if (first != 0) {
            func_004E1F90(0, 0, arg0);
        }
        if (s1[0xC] == 1) {
            func_00473A88(arg0, 4, -1);
            return;
        }
        *(f32 *)(s1 + 4) += 0.01f;
        if (*(f32 *)(s1 + 4) >= 1.0f) {
            *(f32 *)(s1 + 4) = 1.0f;
            func_00473A88(arg0, 3, -1);
        }
        func_L05_003E1F28(arg0);
        break;
    }
    case 3:
        if (s1[0xC] == 1) {
            func_00473A88(arg0, 4, -1);
        }
        break;
    case 4: {
        s32 first;
        u8 flags = arg0[0xBE];
        if ((flags ^ 1) & 1) {
            first = 1;
            arg0[0xBE] = flags | 1;
        } else {
            first = 0;
        }
        if (first != 0) {
            func_004E1F90(0, 0, arg0);
        }
        if (s1[0xC] == 0) {
            func_00473A88(arg0, 2, -1);
            return;
        }
        *(f32 *)(s1 + 4) -= 0.01f;
        if (*(f32 *)(s1 + 4) <= 0.0f) {
            *(f32 *)(s1 + 4) = 0.0f;
            func_00473A88(arg0, 1, -1);
        }
        func_L05_003E1F28(arg0);
        break;
    }
    }
}
