#include "common.h"

extern f32 func_L00_005BCE18(f32 x);
extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);

// Step a counter (capped at 20) and a float toward a scaled angle, then return a packed colour, or 0x600000FF when arg2 is set.
u32 func_L01_0063B490(f32 *arg0, s32 *arg1, s32 arg2, f32 fparg0) {
    s32 v;
    s32 a;
    s32 c;
    s32 s0;
    s32 s1;
    f32 t;
    u32 rv;

    v = *arg1 + 1;
    a = v < 0x15;
    *arg1 = (a != 0) ? v : 0x14;
    t = func_L00_005BCFE8(*arg0, fparg0 * 0.017453292f * 0.016666668f);
    *arg0 = t;
    c = (*arg1 * 5) << 24;
    s1 = c | 0xFFFFFF;
    s0 = c | 0xFF0F;
    rv = func_L00_005BD140(s0, s1, (func_L00_005BCE18(t) * 0.5f) + 0.5f);
    return (arg2 != 0) ? 0x600000FF : rv;
}
