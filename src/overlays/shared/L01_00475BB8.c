#include "common.h"
#include "vu0.h"

extern u8 *func_0046B930(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(u8 *, s32, s32);

u8 *func_L01_00475BB8(u8 *arg0, s32 arg1) {
    u8 *s1 = func_0046B930(0x262B, 0xAA0);
    u8 *a0;
    u8 *a2;
    u8 *s0;

    if (s1 == NULL) {
        return NULL;
    }
    if (arg0 == NULL) {
        return NULL;
    }
    a0 = *(u8 **)(arg0 + 0xAC);
    *(u8 **)(s1 + 0xB8) = arg0;
    a2 = s1 + 0xC0;
    *(u8 *)(s1 + 0x30) = 0xFF;
    *(u16 *)(s1 + 0x32) = 0xFF;
    *(u16 *)(s1 + 0x34) |= 0x100;
    *(u8 *)(s1 + 0x31) = 1;
    *(u8 *)(s1 + 0x67) = 0;
    s0 = *(u8 **)(s1 + 0xAC);
    *(vu0_q *)(s1 + 0x10) = *(vu0_q *)(a0 + 0x30);
    *(vu0_q *)(s1 + 0xC0) = *(vu0_q *)(a0 + 0x0);
    *(vu0_q *)(a2 + 0x10) = *(vu0_q *)(a0 + 0x10);
    *(vu0_q *)(a2 + 0x20) = *(vu0_q *)(a0 + 0x20);
    *(s32 *)(s0 + 0xF0) = *(s32 *)(a0 + 0x40);
    *(u8 *)(s0 + 0xF4) = 0xF;
    *(u8 *)(s0 + 0xF6) = 0xF;
    *(u8 *)(s0 + 0xF5) = *(u8 *)(a0 + 0x45);
    *(f32 *)(s0 + 0xF8) = func_004725D8(-3.1415927f, 3.1415927f);
    *(s32 *)(s0 + 0xFC) = arg1;
    if (arg1 == 0) {
        *(u8 *)(s0 + 0xF7) = 1;
    } else {
        *(s32 *)(s0 + 0xA98) = 0xF;
    }
    func_00473A88(s1, 0, -1);
    return s1;
}
