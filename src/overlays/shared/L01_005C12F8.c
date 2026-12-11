/* cflags: @divpad */
#include "common.h"

/* Builds a 0x40-byte record from the two 16-byte blocks, the scaled ratio and the counts, then returns. */
typedef int u128 __attribute__((mode(TI)));
extern void *func_L00_00607800(s32 arg0);
extern s32 D_298978[];

void func_L01_005C12F8(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5) {
    u8 *r;
    u8 *sub;
    f32 ratio;

    if (arg4 == 0) {
        return;
    }
    r = func_L00_00607800(8);
    if (r == NULL) {
        return;
    }
    *(u128 *)(r + 0x10) = *(u128 *)arg0;
    r[9] = 0xA4;
    r[3] = 0x48;
    ratio = arg5 / (f32)arg4;
    *(s32 *)(r + 0x4) = arg2;
    r[1] = 0;
    *(s32 *)(r + 0xC) = 0;
    r[8] = 0;
    r[2] = *(u8 *)D_298978[0];
    *(u128 *)(r + 0x20) = *(u128 *)arg1;
    *(s16 *)(r + 0xA) = (s16)arg4;
    sub = r + 0x20;
    *(f32 *)(sub + 0x1C) = ratio;
    *(s32 *)(sub + 0x10) = arg2;
    *(s32 *)(sub + 0x18) = arg4;
    *(s32 *)(sub + 0x14) = arg3;
}
