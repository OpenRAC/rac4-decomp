#include "common.h"

#include "vu0.h"
typedef int u128 __attribute__((mode(TI)));
extern f32 func_L00_005BCEC8(f32, f32);
extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern void func_L00_005E8188(s32, u128, s32, s32, f32, f32, s32, s32, f32);
extern void *func_L00_005EAC30(void *);
extern void func_L01_00485A98(void *);

/* Allocates a 0x40-byte record for arg0, copies two 128-bit vectors into it and its sub-block, and sets its floats from the arguments. */
void *func_L01_00485B28(void *arg0, u128 *arg1, u128 *arg2, s32 arg3, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    u8 *s0;
    u8 *s1;
    void *p;
    f32 f20;
    f32 f70;
    u8 b30;

    s0 = func_L00_005DD000(0x1D26, 0x40);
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
        *(u128 *)(s0 + 0x10) = *arg2;
        *(u128 *)(s1 + 0x30) = *arg1;
        *(f32 *)(s0 + 0xF8) = func_L00_005BCEC8(vec_x(*arg1), vec_y(*arg1));
        *(u128 *)s1 = *(u128 *)(s0 + 0x10);
        *(u8 *)(s0 + 0x20) = 3;
        *(s32 *)(s1 + 0x18) = 0x14;
        if (*(void **)(s0 + 0xB8) != 0) {
            p = func_L00_005EAC30(*(void **)(s0 + 0xB8));
            if (p != 0) f20 = (f32)*(u8 *)((u8 *)p + 0xA);
        }
        if (fparg3 != 0.0f) {
            f20 = fparg3;
            *(f32 *)(s1 + 0x10) = f20;
        }
        func_L00_005E8188(*(void **)(s0 + 0xB8), *(u128 *)(s0 + 0x10), 1, 0, 2.0f, f20, 1, 0, 1.0f);
        *(f32 *)(s1 + 0x1C) = fparg0;
        *(f32 *)(s1 + 0x24) = fparg1;
        *(f32 *)(s1 + 0x28) = fparg2;
        *(s32 *)(s1 + 0x2C) = arg3;
        if (arg3 != 0) func_L01_00485A98(s0);
    }
    return s0;
}
