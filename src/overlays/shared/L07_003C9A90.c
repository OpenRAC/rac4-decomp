#include "common.h"

extern void func_L00_005DD4A0(void *);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern s32 D_0021EA58;
extern s32 D_222614;
typedef int u128 __attribute__((mode(TI)));

/* Resets the object's record from its slot, then dispatches on the global state D_0021EA58. */
void func_L07_003C9A90(u8 *arg0) {
    s32 base;
    u8 *s0;
    f32 f;

    base = D_222614;
    s0 = *(u8 **)(arg0 + 0xAC);
    f = *(f32 *)((*(s32 *)(s0 + 0x8) << 8) + base + 0xF8);
    *(s32 *)(s0 + 0x14) = 0;
    *(f32 *)(s0 + 0x1C) = f;
    *(s32 *)(s0 + 0x18) = 0;
    *(u128 *)(s0 + 0x20) = *(u128 *)(arg0 + 0x10);
    *(f32 *)(s0 + 0x30) = 3.31f;
    arg0[0x30] = 0xFF;
    func_L01_00591BD8(arg0, 1, -1);
    if (D_0021EA58 == 2) {
        func_L01_00591BD8(arg0, 1, -1);
        return;
    }
    if (D_0021EA58 == 3) {
        if (*(s32 *)s0 >= 0) {
            func_L00_005DD4A0((u8 *)D_222614 + (*(s32 *)s0 << 8));
            *(s32 *)s0 = -1;
        }
        *(f32 *)(s0 + 0x14) = 4.0f;
        func_L01_00591BD8(arg0, 5, -1);
        return;
    }
    if (D_0021EA58 >= 4) {
        if (*(s32 *)s0 >= 0) {
            func_L00_005DD4A0((u8 *)D_222614 + (*(s32 *)s0 << 8));
            *(s32 *)s0 = -1;
        }
        *(f32 *)(s0 + 0x14) = 5.0f;
        func_L01_00591BD8(arg0, 10, -1);
        return;
    }
    func_L00_005DD4A0(arg0);
}
