/* cflags: -mno-split-addresses */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void *func_L00_005BD3C0(s16);
extern void func_L00_0066AA58(void *, void *, s32);
extern s32 func_L00_0066CC08(void *, s32);
extern void func_L00_0066CD78(s32);
extern void func_L01_004D6DD8(void *);
extern void func_L01_00599C28(void *, u128, void *, void *);
extern u128 D_222B50[];

// Update height offset, sound handle state, and transform from local position vector.
void func_L01_004D7008(void *arg0) {
    u8 *s1 = (u8 *)arg0;
    u8 *s0 = *(u8 **)(s1 + 0xAC);
    u128 vec = *(u128 *)(s1 + 0xF0);
    f32 h = *(f32 *)(s0 + 0x2B0);
    f32 d;

    *(f32 *)(s0 + 0x240) = ((f32 *)&vec)[2] - h;
    *(f32 *)(s1 + 0xF8) = h;
    d = *(f32 *)(s0 + 0x2D0);
    *(f32 *)(s0 + 0x250) = d;
    *(f32 *)(s0 + 0x1A8) = d;
    *(f32 *)(s0 + 0x228) = d;

    if (s1[0x20] != 2) {
        func_L01_004D6DD8(arg0);
    }

    if (fabsf(*(f32 *)(s0 + 0x240)) > 0.0f || fabsf(*(f32 *)(s0 + 0x244)) > 0.0f) {
        if (*(s32 *)(s0 + 0x264) == -1 || !func_L00_0066CC08(arg0, *(s16 *)(s0 + 0x264))) {
            *(s32 *)(s0 + 0x264) = -1;
            func_L00_0066AA58(s0 + 0x264, arg0, 4);
        }
    } else {
        u8 *p = func_L00_005BD3C0(*(s16 *)(s0 + 0x264));
        if (p != 0 && arg0 == *(void **)(p + 0x1C) && p[0x10] != 0) {
            func_L00_0066CD78(*(s32 *)(s0 + 0x264));
            *(s32 *)(s0 + 0x264) = -1;
        }
    }

    func_L01_00599C28(s0 + 0x50, D_222B50[0], &vec, s1 + 0xF0);
}
