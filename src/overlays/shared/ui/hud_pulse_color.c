#include "common.h"
#include "names/levels.h"

extern f32 func_L00_005BCE18(f32 x);
extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);

// Step a counter (capped at 20) and a float toward a scaled angle, then return a packed colour, or 0x600000FF when use_red is set.
u32 hud_pulse_color(f32 *phase, s32 *fade, s32 use_red, f32 speed) {
    s32 next;
    s32 a;
    s32 c;
    s32 s0;
    s32 s1;
    f32 t;
    u32 color;

    next = *fade + 1;
    a = next < 0x15;
    *fade = (a != 0) ? next : 0x14;
    t = func_L00_005BCFE8(*phase, speed * 0.017453292f * 0.016666668f);
    *phase = t;
    c = (*fade * 5) << 24;
    s1 = c | 0xFFFFFF;
    s0 = c | 0xFF0F;
    color = func_L00_005BD140(s0, s1, (func_L00_005BCE18(t) * 0.5f) + 0.5f);
    return (use_red != 0) ? 0x600000FF : color;
}
