#include "vu0.h"

s32 D_L01_00222718 = -2143272896;
extern s32 func_001633D8(void);
extern s32 func_L01_00429658(u8 *, u8 *, u8 *, s32, u8 *, s32, f32, f32, u32);
extern void func_L01_00428C00(s32, s32);
extern void func_L01_00428BB0(s32, s32);
extern s32 D_L01_00223E78;
extern void func_L01_00428BE0(s32, s32);
extern void func_L01_00428BF0(s32, s32);
extern s32 func_004E1F90(s32, s32, u8 *);
extern u8 D_L01_003BDE20[];
extern void func_L01_004425F0(u8 *, vu0_q, f32, f32, s32, s32, s32, s32, f32);

s32 func_L01_004FE4D0(u8 *arg0, s32 arg1, vu0_q arg2, vu0_q arg3) {
    u8 scratch[0x20] __attribute__((aligned(16)));
    u8 *ptr1;
    s32 value2;
    s32 value3;
    s32 value4;

    *(vu0_q *)(scratch + 0x10) = arg3;
    *(vu0_q *)(scratch) = arg2;
    ptr1 = *(u8 **)(arg0 + 0xAC);
    value2 = func_001633D8();
    value3 = func_L01_00429658(scratch, (scratch + 0x10), arg0, ((value2 & 3) == 0 ? 1 : -1), ((u8 *)&D_L01_00222718), -1, 6.0f, (f32)(*(u8 *)(ptr1 + 0x58)), -1);
    if (value3 != 0) {
        func_L01_00428C00(value3, 0x801);
        func_L01_00428BB0(value3, 0);
        func_L01_00428BE0(value3, D_L01_00223E78);
        func_L01_00428BF0(value3, 50);
        func_004E1F90(1, 0, arg0);
        value4 = *(s32 *)(((s32)((u32)(D_L01_00223E78) << 4) + D_L01_003BDE20));
        func_L01_004425F0(arg0, vu0_axis_w(), 0.75f, 0.75f, 0, arg1, (value4 | 0x40000000), (value4 | 0x80000000), 1.0f);
    }
    return value3;
}
