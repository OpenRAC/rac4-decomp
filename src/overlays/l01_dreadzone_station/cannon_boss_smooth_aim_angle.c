/* cflags: -ffast-math */
#include "common.h"

#include "vu0.h"
#include "names/levels.h"
extern f32 func_L00_005BCEC8(f32, f32);
extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern f32 func_L00_005BD030(f32, f32);

/* Clamps and smooths the angle from the object to its target. */
void cannon_boss_smooth_aim_angle(u8 *a0)
{
    u8 *fAC = *(u8 **)(a0 + 0xAC);
    vu0_q origin = *(vu0_q *)(a0 + 0x10);
    u8 *target = *(u8 **)(fAC + 0x320);
    vu0_q dest = *(vu0_q *)(target + 0x10);
    f32 upper = 1.57079632679f;
    f32 lower = -upper;
    f32 angle = func_L00_005BCEC8(vec_x(dest) - vec_x(origin), vec_y(dest) - vec_y(origin));
    angle = func_L00_005BD030(angle, *(f32 *)(a0 + 0xF8));
    angle = upper < angle ? upper : angle;
    angle = lower > angle ? lower : angle;
    if (*(u16 *)(a0 + 0x34) & 0x8000)
        angle = -angle;
    angle = func_L00_005BCFE8(angle, *(f32 *)(fAC + 0x508));
    angle = upper < angle ? upper : angle;
    angle = lower > angle ? lower : angle;
    *(f32 *)(fAC + 0x508) = angle;
}
