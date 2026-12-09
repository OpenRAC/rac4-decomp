#include "common.h"

/* When the object at arg0 has a live sub-object in a given state, advance its float at 0x231C and store a blended result at +0x60. */
extern f32 D_0021DDF4;
extern f32 func_L00_005BCE18(f32 x);
extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);

void func_L00_006B19F0(u8 *arg0) {
    u8 *s1;
    f32 temp_f0;

    s1 = *(u8 **)(arg0 + 0x22F0);
    if (s1 != 0 && *(s32 *)(arg0 + 0x25CC) != 0x63 && ((s1[0x34] ^ 1) & 1) && *(s32 *)(arg0 + 0x2310) >= 0x17 && *(s32 *)(arg0 + 0x2318) == 3) {
        temp_f0 = func_L00_005BCFE8(*(f32 *)(arg0 + 0x231C), D_0021DDF4 * 3.4906585f * *(f32 *)(arg0 + 0x25C4));
        *(f32 *)(arg0 + 0x231C) = temp_f0;
        *(u32 *)(s1 + 0x60) = func_L00_005BD140(0xFFDFDFDF, 0xFF20205F, (func_L00_005BCE18(temp_f0) * 0.5f) + 0.5f);
    }
}
