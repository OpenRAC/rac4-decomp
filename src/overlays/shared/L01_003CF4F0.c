#include "common.h"

extern s32 D_0021E948;
extern u8 D_00222A9C;
extern void func_L01_003CF580(void);
extern s32 func_L01_00573DA0(void);
extern void func_L01_00573D00(void);
extern void func_00473A88(u8 *, s32, s32);
extern void func_004493E8(u8 *, void (*)(void), u8 *);

void func_L01_003CF4F0(u8 *arg0) {
    switch (arg0[0x20]) {
    case 0:
        if (D_0021E948 == 0) {
            if (func_L01_00573DA0() != 0) {
                func_00473A88(arg0, 1, -1);
            }
            break;
        }
    case 1:
        func_L01_00573D00();
        func_004493E8(&D_00222A9C, func_L01_003CF580, arg0);
        break;
    }
}
