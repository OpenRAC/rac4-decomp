#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 D_003A4F48[];
extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern void func_L00_005E4118(void *);

// Step the two angles (+0xF8, +0xF4) of each object in the list at +0xE0 toward the table values, then copy +0x10 and refresh it.
void func_L06_004C7F78(u8 *arg0) {
    u8 *s3;
    u8 *s0;
    u8 *s2;
    u8 *base;
    u8 **s1;
    s32 n;
    f32 t;

    s3 = *(u8 **)(arg0 + 0xAC);
    n = 0;
    if (*(s16 *)(s3 + 0xF8) >= 0) {
        base = D_003A4F48;
        s2 = base + 8;
        s1 = (u8 **)(s3 + 0xE0);
        do {
            n += 1;
            s0 = *s1;
            s1 += 1;
            *(f32 *)(s0 + 0xF8) = func_L00_005BCFE8(*(f32 *)(s0 + 0xF8), *(f32 *)(s2 - 4) * 0.0174532924f * 0.0166666675f);
            t = *(f32 *)s2;
            s2 += 0xC;
            *(f32 *)(s0 + 0xF4) = func_L00_005BCFE8(*(f32 *)(s0 + 0xF4), t * 0.0174532924f * 0.0166666675f);
            *(u128 *)(s0 + 0x10) = *(u128 *)(arg0 + 0x10);
            func_L00_005E4118(s0);
        } while (*(s16 *)(s3 + 0xF8) >= n);
    }
}
