#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_21DDB4;
extern s32 D_21E4F8;
extern u8 D_231480[];

/* Appends one 64-byte record to the D_231480 table when fewer than 14 are in use. */
void func_L01_00539B70(s32 arg0, s32 arg1, u32 arg2, u128 *arg3, s32 arg4, s32 arg5, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4, f32 fparg5, f32 fparg6) {
    u8 *base;
    u8 *cp;
    s32 t3;
    s32 n;
    u8 *rec;

    if (D_21DDB4 != 2) {
        base = D_231480;
        n = *(s32 *)(base + 0x380);
        if (n < 14) {
            t3 = D_21E4F8;
            rec = base + (n << 6);
            *(s32 *)(rec + 0x20) = arg1;
            *(f32 *)(rec + 0x10) = fparg0;
            *(s32 *)(rec + 0x18) = arg4;
            *(f32 *)(rec + 0x1C) = fparg1;
            *(f32 *)(rec + 0x38) = fparg5;
            *(f32 *)(rec + 0x3C) = fparg6;
            *(u8 *)(rec + 0x25) = arg0;
            *(u32 *)(rec + 0x14) = arg2;
            if (t3 < (s32)(arg2 >> 24)) {
                *(u32 *)(rec + 0x14) = (arg2 & 0xFFFFFF) | (t3 << 24);
            }
            *(f32 *)(rec + 0x30) = fparg3;
            *(f32 *)(rec + 0x34) = fparg4;
            if (arg3 != NULL) {
                *(u128 *)rec = *arg3;
                *(u8 *)(rec + 0x24) = 1;
            } else {
                *(u8 *)(rec + 0x24) = 0;
            }
            if (arg5 == -1) {
                *(s32 *)(rec + 0x2C) = 2;
                *(f32 *)(rec + 0x28) = 1.5707964f;
                *(s16 *)(rec + 0x26) = 0;
            } else {
                *(s16 *)(rec + 0x26) = 4;
                *(f32 *)(rec + 0x28) = fparg2;
                *(s32 *)(rec + 0x2C) = arg5;
            }
            cp = D_231480;
            *(s32 *)(cp + 0x380) = *(s32 *)(cp + 0x380) + 1;
        }
    }
}
