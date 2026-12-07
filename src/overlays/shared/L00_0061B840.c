#include "common.h"

extern s32 func_L00_005BC9B8(void *);
extern void func_L00_00607960(void *);
extern s32 func_L00_005BD140(s32, s32, f32);
extern f32 D_0021EDFC;

void func_L00_0061B840(char *a) {
    char *p;
    if (func_L00_005BC9B8(a + 0xA) != 0 || *(f32 *)(a + 0xC) < D_0021EDFC * 210000.0f) {
        func_L00_00607960(a);
    } else {
        p = a + 0x20;
        *(s32 *)(a + 0x4) = func_L00_005BD140(*(s32 *)(p + 0x8), *(s32 *)(p + 0x4), (f32)*(s16 *)(a + 0xA) * *(f32 *)(p + 0xC));
        *(f32 *)(a + 0xC) = *(f32 *)(a + 0xC) + *(f32 *)(a + 0x20);
    }
}
