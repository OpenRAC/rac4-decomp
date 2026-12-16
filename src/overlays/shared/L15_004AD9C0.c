#include "common.h"

extern void func_L15_004ADB18(void);
extern f32 func_00453B10(f32, f32);
extern void func_L15_004ADC10(u8 *);
extern s32 func_L15_004ADB68(u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern void func_L15_004ADD98(u8 *);
extern void func_0046BDD0(u8 *);

void func_L15_004AD9C0(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    if (*(u8 *)(arg0 + 0x20) == 0) {
        func_L15_004ADB18();
    }
    *(f32 *)(arg0 + 0xF8) = func_00453B10(*(f32 *)(arg0 + 0xF8), 0.0043633235f);
    func_L15_004ADC10(arg0);

    switch (*(u8 *)(arg0 + 0x20)) {
    case 1:
        if (func_L15_004ADB68(arg0) != 0) {
            func_00473A88(arg0, 2, -1);
        }
        break;
    case 2:
        *(u16 *)(arg0 + 0x6A) += 1;
        if (*(u16 *)(arg0 + 0x6A) >= (s32)((f32)*(s32 *)(s1 + 0x80) * 60.0f)) {
            func_L15_004ADD98(arg0);
            *(u8 *)(arg0 + 0x31) = 0;
            *(s32 *)(arg0 + 0x98) = 0;
            *(u16 *)(arg0 + 0x34) |= 1;
            func_00473A88(arg0, 3, -1);
        }
        break;
    case 3:
        *(u16 *)(arg0 + 0x6A) += 1;
        if (*(u16 *)(arg0 + 0x6A) >= (s32)((f32)*(s32 *)(s1 + 0x84) * 60.0f)) {
            func_0046BDD0(arg0);
        }
        break;
    }
}
