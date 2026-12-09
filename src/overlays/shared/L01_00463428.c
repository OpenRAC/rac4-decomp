#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_L00_005DD000(s32, s32);
extern f32 func_L00_005E6118(f32, f32);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);

/* Create a 0x20-byte record, fill its two 128-bit blocks and fields, and set it to state -1. */
u8 *func_L01_00463428(u128 a0, u128 a1, s32 arg2, f32 fparg0, f32 fparg1) {
    u8 *obj;
    u8 *s0;
    u8 *ret;
    f32 c1;
    f32 c2;

    obj = func_L00_005DD000(0x2455, 0x20);
    if (obj != NULL) {
        s0 = *(u8 **)(obj + 0xAC);
        *(s16 *)(obj + 0x32) = 0x20;
        *(u8 *)(obj + 0x30) = 0xFF;
        *(f32 *)(obj + 0x70) = *(f32 *)(obj + 0x70) * (fparg1 * 0.4f);
        *(u128 *)(obj + 0x10) = a0;
        c1 = 0.104719765f;
        c2 = 0.209439531f;
        *(u128 *)s0 = a1;
        *(f32 *)(s0 + 0x10) = fparg0;
        *(s16 *)(s0 + 0x14) = arg2;
        *(s16 *)(s0 + 0x16) = arg2 - 0xF;
        *(f32 *)(s0 + 0x18) = func_L00_005E6118(c1, c2);
        *(f32 *)(s0 + 0x1C) = func_L00_005E6118(c1, c2);
        func_L01_00591BD8(obj, 0, -1);
        ret = obj;
    } else {
        ret = NULL;
    }
    return ret;
}
