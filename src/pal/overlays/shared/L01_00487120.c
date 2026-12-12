#include "common.h"
#include "vu0.h"

extern f32 func_00454208(f32, f32);
extern u8 *func_0046C1F0(s32 arg0, s32 arg1);
extern void func_00474BB0(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void *func_00476690(void *);
extern void func_L01_00487090(void *);

/* Allocates a 0x40-byte record for arg0, copies two 128-bit vectors into it and its sub-block, and sets its floats from the arguments. */
void *func_L01_00487120(void *arg0, vu0_q *arg1, vu0_q *arg2, s32 arg3, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3)
{
    u8 *s0;
    u8 *s1;
    void *p;
    f32 f20;
    f32 f70;
    u8 b30;

    s0 = func_0046C1F0(0x1D26, 0x40);
    if (s0 != 0) {
        b30 = *(u8 *)((u8 *)arg0 + 0x30);
        *(void **)(s0 + 0xB8) = arg0;
        *(u8 *)(s0 + 0x30) = b30;
        f70 = *(f32 *)(s0 + 0x70) * 0.5f;
        *(u16 *)(s0 + 0x32) = *(u16 *)((u8 *)arg0 + 0x32);
        *(u8 *)(s0 + 0x31) = 1;
        *(u8 *)(s0 + 0x20) = 0;
        s1 = *(u8 **)(s0 + 0xAC);
        *(u64 *)(s0 + 0x38) = *(u64 *)((u8 *)arg0 + 0x38);
        *(f32 *)(s0 + 0x70) = f70;
        f20 = 2.0f;
        *(vu0_q *)(s0 + 0x10) = *arg2;
        *(vu0_q *)(s1 + 0x30) = *arg1;
        *(f32 *)(s0 + 0xF8) = func_00454208(vec_x(*arg1), vec_y(*arg1));
        *(vu0_q *)s1 = *(vu0_q *)(s0 + 0x10);
        *(u8 *)(s0 + 0x20) = 3;
        *(s32 *)(s1 + 0x18) = 0x11;
        if (*(void **)(s0 + 0xB8) != 0) {
            p = func_00476690(*(void **)(s0 + 0xB8));
            if (p != 0)
                f20 = (f32)*(u8 *)((u8 *)p + 0xA);
        }
        if (fparg3 != 0.0f) {
            f20 = fparg3;
            *(f32 *)(s1 + 0x10) = f20;
        }
        func_00474BB0(*(void **)(s0 + 0xB8), *(vu0_q *)(s0 + 0x10), 1, 0, 2.0f, f20, 1.0f, 1, 0);
        *(f32 *)(s1 + 0x1C) = fparg0;
        *(f32 *)(s1 + 0x24) = fparg1;
        *(f32 *)(s1 + 0x28) = fparg2;
        *(s32 *)(s1 + 0x2C) = arg3;
        if (arg3 != 0)
            func_L01_00487090(s0);
    }
    return s0;
}
